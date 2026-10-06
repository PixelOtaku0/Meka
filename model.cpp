#include <algorithm>
#include <cmath>
#include <filesystem>
#include <initializer_list>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <utils.hpp>
#include <model.hpp>
#include <graphics/texture.hpp>
#include <systems/assetManager.hpp>


namespace mk {


	Ref<Material> Material::Create(const MaterialCreateConfig& createConfig) {
		Ref<Material> material = MakeRef<Material>();

		material->pipeline					= createConfig.pipeline;

		material->metallic					= createConfig.metallic;
		material->roughness					= createConfig.roughness;
		material->opacity					= createConfig.opacity;
		material->alphaThreshold			= createConfig.alphaThreshold;

		material->albedoTexture				= createConfig.albedoTexture;
		material->opacityTexture			= createConfig.opacityTexture;
		material->emissiveTexture			= createConfig.emissiveTexture;
		material->normalTexture				= createConfig.normalTexture;
		material->metallicTexture			= createConfig.metallicTexture;
		material->roughnessTexture			= createConfig.roughnessTexture;
		material->ambientOcclusionTexture	= createConfig.ambientOcclusionTexture;

		material->albedoColor				= createConfig.albedoColor;
		material->emissiveColor				= createConfig.emissiveColor;

		return material;
	}

	void Mesh::setupMesh() {

		vao.bind();

		VertexLayout layout = {};
		layout.attributes = {
			{ 0, AttributeType::FLOAT3, false, offsetof(Vertex3D, position) },
			{ 1, AttributeType::FLOAT3, false, offsetof(Vertex3D, tangent) },
			{ 2, AttributeType::FLOAT3, false, offsetof(Vertex3D, bitangent) },
			{ 3, AttributeType::FLOAT3, false, offsetof(Vertex3D, normal) },
			{ 4, AttributeType::FLOAT2, false, offsetof(Vertex3D, uv) }
		};

		vbo.create(vertices.data(), vertices.size() * sizeof(Vertex3D));
		vao.setVertexBuffer(0, vbo, layout);

		ibo.create(indices.data(), indices.size() * sizeof(u32));
		vao.setIndexBuffer(ibo);
	}


	// ============================================================================================
	//  MODEL LOADER
	//
	//  Load() does this, in order:
	//    1. ask assimp to read the file (and flatten its node hierarchy, see `flags` below)
	//    2. build one engine Material for every assimp material  (shared by all meshes that use it)
	//    3. build one engine Mesh for every assimp mesh and upload it to the GPU
	//
	//  Every material / texture the loader creates gets a name that starts with the model's own path
	//  ("assets/hero.glb#material0", "assets/hero.glb#*0"), so two different things can never end up with the same name.
	// ============================================================================================

	namespace {

		// Everything the helper functions need to know about the file that is currently being loaded.
		struct LoadContext {
			const aiScene* scene = nullptr;
			path modelDir;								// the folder the model file is in (texture paths inside the file are relative to it)
			std::string modelKey;						// the model's own path as a string, used to build unique names
			std::vector<AssetHandle> materials;			// materials[i] = the engine material for assimp material i
		};


		// ---------- TEXTURES ----------

		// Find the first texture the material has out of `types` (tried in order) and load it.
		// Returns the default white texture ("no texture") if there is none or it can't be loaded, so a bad path never crashes anything.
		AssetHandle loadModelTexture(LoadContext& ctx, const aiMaterial* material, std::initializer_list<aiTextureType> types, bool srgb) {

			const AssetHandle none = AssetManager::getDefaultTexture();

			aiString texturePath;
			bool found = false;
			for (aiTextureType type : types) {
				if (material->GetTextureCount(type) > 0 && material->GetTexture(type, 0, &texturePath) == aiReturn_SUCCESS) {
					found = true;
					break;
				}
			}
			if (!found) return none;

			// Model textures should be smooth and use their mipmaps (the old loader used NEAREST for everything).
			TextureSettings settings = {};
			settings.MIN_FILTER = TextureMinFilter::LINEAR_MIPMAP_LINEAR;
			settings.MAG_FILTER = TextureMagFilter::LINEAR;

			const char* reference = texturePath.C_Str();


			// ---------- Embedded in the model file. The reference looks like "*0", "*1", ... ----------
			if (reference[0] == '*') {

				// Unique per image. (NOT `aiTexture::mFilename`, which is usually empty in .glb files, so every image would get the same name.)
				std::string name = ctx.modelKey + "#" + reference;
				if (AssetHandle existing = AssetManager::getHandle(name)) return existing;

				const aiTexture* embedded = ctx.scene->GetEmbeddedTexture(reference);
				if (!embedded) {
					println("[Model] '{}' refers to the embedded texture '{}', but it doesn't exist", ctx.modelKey, reference);
					return none;
				}

				// Compressed image (png, jpg, ...) stored as it is. `mWidth` is its size in bytes.
				if (embedded->mHeight == 0) {
					TextureLoadConfig loadConfig = {};
					loadConfig.type          = TextureLoadType::MEMORY;
					loadConfig.imagePtr      = reinterpret_cast<const u8*>(embedded->pcData);
					loadConfig.imageDataSize = embedded->mWidth;
					// TODO(sRGB): loadConfig.sRGB = srgb;		<- once TextureLoadConfig has that flag

					AssetHandle handle = AssetManager::loadTexture(name, loadConfig, settings);
					return handle ? handle : none;
				}

				// Raw pixels (width * height texels, each one is b, g, r, a).
				const u32 w = embedded->mWidth;
				const u32 h = embedded->mHeight;

				std::vector<u8> pixels(u64(w) * h * 4);
				for (u32 y = 0; y < h; y++) {
					for (u32 x = 0; x < w; x++) {
						const aiTexel& texel = embedded->pcData[(h - 1 - y) * w + x];		// rows are flipped, same as stb_image does for normal files
						u8* out = &pixels[(u64(y) * w + x) * 4];
						out[0] = texel.r;
						out[1] = texel.g;
						out[2] = texel.b;
						out[3] = texel.a;
					}
				}

				TextureCreateConfig createConfig = {};
				createConfig.Width  = static_cast<i32>(w);
				createConfig.Height = static_cast<i32>(h);
				createConfig.Format = srgb ? TextureFormat::SRGBA : TextureFormat::RGBA;

				AssetHandle handle = AssetManager::makeTexture(name, createConfig, settings);
				if (!handle) return none;

				AssetManager::getTexture(handle)->SetPixelData(pixels);
				return handle;
			}


			// ---------- A separate file, next to the model ----------
			std::string relative = reference;
			std::replace(relative.begin(), relative.end(), '\\', '/');			// some exporters write Windows-style paths

			path file = ctx.modelDir / relative;
			if (!std::filesystem::exists(file)) {
				// Probably an absolute path from the artist's computer: look for the same file name next to the model instead.
				file = ctx.modelDir / path(relative).filename();
			}
			if (!std::filesystem::exists(file)) {
				println("[Model] '{}' uses the texture '{}', but that file doesn't exist", ctx.modelKey, reference);
				return none;
			}

			TextureLoadConfig loadConfig = {};
			loadConfig.type = TextureLoadType::DISK;
			// TODO(sRGB): loadConfig.sRGB = srgb;		<- once TextureLoadConfig has that flag

			AssetHandle handle = AssetManager::loadTexture(file, loadConfig, settings);
			if (!handle) {
				println("[Model] '{}' uses the texture '{}', but it isn't part of the project (is it inside the project folder?)", ctx.modelKey, file.string());
				return none;
			}
			return handle;
		}


		// ---------- MATERIALS ----------

		// Build the engine Material for assimp material number `index`.
		AssetHandle loadMaterial(LoadContext& ctx, u32 index) {

			const aiMaterial* src = ctx.scene->mMaterials[index];

			// One engine material per assimp material, named after the model + the material's number.
			// (The old code named every material "<model>/material", so they all collided.)
			std::string name = ctx.modelKey + "#material" + std::to_string(index);
			AssetHandle handle = AssetManager::getHandle(name);
			if (!handle) handle = AssetManager::makeMaterial(name, {});

			Ref<Material> material = AssetManager::getMaterial(handle);
			if (!material) return handle;

			// ----- Numbers and colors (these were never read before, so untextured models always came out white) -----
			aiColor4D color;
			if (src->Get(AI_MATKEY_BASE_COLOR, color) == aiReturn_SUCCESS || src->Get(AI_MATKEY_COLOR_DIFFUSE, color) == aiReturn_SUCCESS)
				material->albedoColor = vec4(color.r, color.g, color.b, color.a);

			aiColor3D emissive;
			if (src->Get(AI_MATKEY_COLOR_EMISSIVE, emissive) == aiReturn_SUCCESS)
				material->emissiveColor = vec4(emissive.r, emissive.g, emissive.b, 1.0f);

			float value = 0.0f;
			bool hasMetallicFactor  = (src->Get(AI_MATKEY_METALLIC_FACTOR,  value) == aiReturn_SUCCESS);
			if (hasMetallicFactor) material->metallic = value;

			bool hasRoughnessFactor = (src->Get(AI_MATKEY_ROUGHNESS_FACTOR, value) == aiReturn_SUCCESS);
			if (hasRoughnessFactor) material->roughness = value;

			if (src->Get(AI_MATKEY_OPACITY, value) == aiReturn_SUCCESS) material->opacity = value;

			// ----- Textures. Several types are tried in order, because OBJ / FBX / glTF files use different slots. -----
			// TODO: pack metallic, roughness, and ao into a single texture
			// TODO: pre-multiply the albedo alpha with the opacity from the opacity texture

			material->albedoTexture				= loadModelTexture(ctx, src, { aiTextureType_BASE_COLOR, aiTextureType_DIFFUSE }, true);
			material->opacityTexture			= loadModelTexture(ctx, src, { aiTextureType_OPACITY }, false);
			material->emissiveTexture			= loadModelTexture(ctx, src, { aiTextureType_EMISSIVE }, true);
			material->normalTexture				= loadModelTexture(ctx, src, { aiTextureType_NORMALS, aiTextureType_HEIGHT }, false);		// OBJ files store normal maps in the "bump" slot
			material->metallicTexture			= loadModelTexture(ctx, src, { aiTextureType_METALNESS }, false);
			material->roughnessTexture			= loadModelTexture(ctx, src, { aiTextureType_DIFFUSE_ROUGHNESS }, false);
			material->ambientOcclusionTexture	= loadModelTexture(ctx, src, { aiTextureType_LIGHTMAP, aiTextureType_AMBIENT_OCCLUSION }, false);

			// The shader multiplies the factor with the texture. A factor that was never set (0 for metallic) would erase the texture.
			const AssetHandle none = AssetManager::getDefaultTexture();
			if (material->metallicTexture  != none && !hasMetallicFactor)  material->metallic  = 1.0f;
			if (material->roughnessTexture != none && !hasRoughnessFactor) material->roughness = 1.0f;

			return handle;
		}

		// Material for a mesh that points at a material number that doesn't exist (shouldn't happen, but a crash is worse).
		AssetHandle getFallbackMaterial(LoadContext& ctx) {
			std::string name = ctx.modelKey + "#material_default";
			AssetHandle handle = AssetManager::getHandle(name);
			return handle ? handle : AssetManager::makeMaterial(name, {});
		}


		// ---------- MESHES ----------

		// Copy one assimp mesh into an engine Mesh (CPU side only, the GPU upload is done by the caller).
		void fillMesh(LoadContext& ctx, const aiMesh* src, Mesh& mesh) {

			mesh.name = src->mName.C_Str();

			// ----- Vertices -----
			mesh.vertices.reserve(src->mNumVertices);
			for (u32 i = 0; i < src->mNumVertices; i++) {

				Vertex3D vertex = {};

				vertex.position = { src->mVertices[i].x, src->mVertices[i].y, src->mVertices[i].z };

				// Normals are copied on their own. (The old code skipped them whenever the tangents were missing, which left them as zero.)
				vec3 normal = src->HasNormals() ? vec3(src->mNormals[i].x, src->mNormals[i].y, src->mNormals[i].z) : vec3(0.0f, 1.0f, 0.0f);
				vertex.normal = { normal.x, normal.y, normal.z };

				if (src->HasTangentsAndBitangents()) {
					vertex.tangent   = { src->mTangents[i].x,   src->mTangents[i].y,   src->mTangents[i].z };
					vertex.bitangent = { src->mBitangents[i].x, src->mBitangents[i].y, src->mBitangents[i].z };
				}
				else {
					// Meshes without UVs have no tangents. Any two vectors that are perpendicular to the normal are fine.
					vec3 tangent   = (std::abs(normal.y) < 0.99f) ? glm::normalize(glm::cross(vec3(0.0f, 1.0f, 0.0f), normal)) : vec3(1.0f, 0.0f, 0.0f);
					vec3 bitangent = glm::cross(normal, tangent);
					vertex.tangent   = { tangent.x,   tangent.y,   tangent.z };
					vertex.bitangent = { bitangent.x, bitangent.y, bitangent.z };
				}

				if (src->HasTextureCoords(0)) {
					vertex.uv = { src->mTextureCoords[0][i].x, src->mTextureCoords[0][i].y };
				}

				mesh.vertices.push_back(vertex);
			}

			// ----- Indices (triangles only) -----
			mesh.indices.reserve(u64(src->mNumFaces) * 3);
			for (u32 i = 0; i < src->mNumFaces; i++) {
				const aiFace& face = src->mFaces[i];
				if (face.mNumIndices != 3) continue;

				mesh.indices.push_back(face.mIndices[0]);
				mesh.indices.push_back(face.mIndices[1]);
				mesh.indices.push_back(face.mIndices[2]);
			}

			// ----- Material (already built, and shared with every other mesh that uses it) -----
			mesh.material = (src->mMaterialIndex < ctx.materials.size()) ? ctx.materials[src->mMaterialIndex] : getFallbackMaterial(ctx);
		}

	} // anonymous namespace


	Ref<Model> Model::Load(const path& modelPath, const ModelLoadConfig& loadConfig) {

		// What assimp should do to the file after reading it.
		constexpr unsigned int flags =
			aiProcess_Triangulate |				// everything becomes triangles
			aiProcess_SortByPType |				// points / lines end up in their own meshes (we skip those below)
			aiProcess_GenSmoothNormals |		// only runs for meshes that have no normals
			aiProcess_CalcTangentSpace |		// tangents + bitangents (needs normals + UVs)
			aiProcess_GenUVCoords |
			aiProcess_JoinIdenticalVertices |
			aiProcess_ImproveCacheLocality |
			aiProcess_FindInvalidData |
			aiProcess_PreTransformVertices;		// bakes every node's transform (position / rotation / scale) into the vertices, so we don't have to walk the node tree.
												// Fine for static models. For animation / skeletons, remove it and keep a matrix per mesh instead.

		Assimp::Importer importer;
		const aiScene* scene = importer.ReadFile(modelPath.string(), flags);

		if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode) {
			println("[Model] failed to load '{}': {}", modelPath.string(), importer.GetErrorString());
			return nullptr;
		}

		LoadContext ctx;
		ctx.scene    = scene;
		ctx.modelDir = modelPath.parent_path();
		ctx.modelKey = modelPath.lexically_normal().generic_string();

		// Build the materials FIRST, so meshes that use the same material share one.
		ctx.materials.reserve(scene->mNumMaterials);
		for (u32 i = 0; i < scene->mNumMaterials; i++) {
			ctx.materials.push_back(loadMaterial(ctx, i));
		}

		// Build the meshes. They are stored in a vector, in file order (the old code stored them in a map keyed by mesh name,
		// so unnamed or duplicate names overwrote each other).
		Ref<Model> model = MakeRef<Model>();
		model->meshes.reserve(scene->mNumMeshes);
		for (u32 i = 0; i < scene->mNumMeshes; i++) {
			const aiMesh* src = scene->mMeshes[i];

			// Skip points and lines, they can't be drawn as triangles.
			if (!(src->mPrimitiveTypes & aiPrimitiveType_TRIANGLE)) continue;

			Mesh& mesh = model->meshes.emplace_back();
			fillMesh(ctx, src, mesh);
			mesh.setupMesh();
		}

		return model;
	}

} // mk
