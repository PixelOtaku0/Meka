#include <assets.hpp>
#include <model.hpp>
#include <texture.hpp>


namespace MK {

	// Vertex3D
	Vertex3D::Vertex3D(std::array<f32, 3> position, std::array<f32, 3> normal, std::array<f32, 2> uv, std::array<f32, 2> bary)
		: position(position), normal(normal), uv(uv), bary(bary) {}

	// Mesh
	void Mesh::del() {
		std::cout << "\033[31mDeleting mesh!\033[0m\n";
	}

	void Mesh::setupMesh() {

		// bind vertex array.
		vao.bind();

		// bind and setup vertex buffer.
		vbo.bind();
		vbo.setData(vertices.data(), vertices.size() * sizeof(Vertex3D));
		vbo.setLayout({
			AttribType::FLOAT3,
			AttribType::FLOAT3,
			AttribType::FLOAT2,
			AttribType::FLOAT2
		});

		// bind and setup index buffer.
		ibo.bind();
		ibo.setData(indices.data(), indices.size() * sizeof(u32));

		// unbind vertex array.
		vao.unbind();
	}



	// Model
	Model::~Model() {
		std::cout << "\033[1;31mDestroying model!\033[0m\n";
		for (auto& [name, mesh] : meshes) mesh.del();
	}

	Ref<Model> Model::Load(path modelPath, const ModelLoadConfig& loadConfig) {

		// Create importer
		Scoped<Assimp::Importer> importer = MakeScoped<Assimp::Importer>();
		const aiScene* scene = importer->ReadFile(modelPath.string(), aiProcess_Triangulate);

		// Check if the model was loaded successfully.
		if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
			ASSERT(0, "Failed to load scene from the file: '" + modelPath.string() + "'\n[Assimp] " + importer->GetErrorString());

		// Process root node and recursively process children.
		std::cout << "\nLoading mesh from '" << modelPath << "'\n";
		Ref<Model> model = MakeRef<Model>();
		model->directory = modelPath;
		model->processNode(scene->mRootNode, scene);
		std::cout << "Successfully loaded mesh: \033[32m'" << modelPath << "'\033[0m\n";

		// return model
		return model;
	}

	void Model::processNode(aiNode* assimp_node, const aiScene* assimp_scene) {

		// if the current node has any meshes, process then add them.
		for (unsigned int i = 0; i < assimp_node->mNumMeshes; i++) {
			processMesh(assimp_scene->mMeshes[assimp_node->mMeshes[i]], assimp_scene);
		};

		// Process children of Meshes
		for (unsigned int i = 0; i < assimp_node->mNumChildren; i++) {
			processNode(assimp_node->mChildren[i], assimp_scene);
		};
	}

	void Model::processMesh(aiMesh* assimp_mesh, const aiScene* assimp_scene) {

		Mesh mesh = {};

		// Process Geometry.
		for (u64 i = 0; i < assimp_mesh->mNumFaces; i++) {
			aiFace face = assimp_mesh->mFaces[i];

			for (u64 j = 0; j < face.mNumIndices; j++) {
				u64 index = face.mIndices[j];

				// Create Vertex
				Vertex3D vertex = {};

				// Position
				vertex.position[0] = assimp_mesh->mVertices[index].x;
				vertex.position[1] = assimp_mesh->mVertices[index].y;
				vertex.position[2] = assimp_mesh->mVertices[index].z;

				// Normal
				vertex.normal[0] = assimp_mesh->mNormals[index].x;
				vertex.normal[1] = assimp_mesh->mNormals[index].y;
				vertex.normal[2] = assimp_mesh->mNormals[index].z;

				// UV
				if (assimp_mesh->mTextureCoords[0]) {
					vertex.uv[0] = assimp_mesh->mTextureCoords[0][index].x;
					vertex.uv[1] = assimp_mesh->mTextureCoords[0][index].y;
				}

				// Barycentric Index
				vertex.bary = { static_cast<f32>(j), 0.0f };

				// Add vertex to mesh
				mesh.vertices.push_back(vertex);
			}
		}

		// Process Materials
		if (assimp_mesh->mMaterialIndex >= 0) {
			aiMaterial* assimp_material = assimp_scene->mMaterials[assimp_mesh->mMaterialIndex];

			mesh.material = AssetManager::makeMaterial(directory / "material", {});
			Ref<Material> material = AssetManager::getMaterial(mesh.material);

			material->getDiffuse() = loadMaterialTextures(assimp_material, aiTextureType_DIFFUSE, assimp_scene);
			material->getSpecular() = loadMaterialTextures(assimp_material, aiTextureType_SPECULAR, assimp_scene);
		};

		// Setup mesh
		mesh.setupMesh();
		meshes[assimp_mesh->mName.C_Str()] = std::move(mesh);
	}
	AssetHandle Model::loadMaterialTextures(aiMaterial* assimp_material, aiTextureType type, const aiScene* assimp_scene) {

		// Just return the default white texture handle if there is no material texture of this type.
		if (assimp_material->GetTextureCount(type) < 1) return AssetManager::getDefaultTexture();

		// Get the first material texture of this type.
		AssetHandle MaterialTexture = {};
		aiString tex;
		assimp_material->GetTexture(type, 0, &tex);

		// Get the texturePath / reference
		const char* texturePath = tex.C_Str();
		std::cout << "found the texture: " << texturePath << std::endl;

		// Texture create settings. TODO: find a way to get these options from the model.
		TextureSettings  settings = {};
		settings.MAG_FILTER = TextureMagFilter::NEAREST;
		settings.MIN_FILTER = TextureMinFilter::NEAREST;

		// Load the texture
		if (texturePath[0] == '*') {
			const aiTexture* embeddedTexture = assimp_scene->GetEmbeddedTexture(texturePath);

			// Compressed binary image data e.g. png, jpeg, etc.
			if (embeddedTexture->mHeight == 0) {

				TextureLoadConfig loadConfig = {};
				loadConfig.type = TextureLoadType::MEMORY;
				loadConfig.imagePtr = (const u8*)embeddedTexture->pcData;
				loadConfig.imageDataSize = embeddedTexture->mWidth;

				MaterialTexture = AssetManager::loadTexture(directory / embeddedTexture->mFilename.C_Str(), loadConfig, settings);
			}

			// Uncompressed/raw image binary data
			else {
				ASSERT(0, "uncompressed binary data not supported yet");		// TODO: Find a way to extract the channel count from the embedded texture.
			}

		}
		else {

			// Load texture from disk.
			TextureLoadConfig loadConfig = {};
			loadConfig.type = TextureLoadType::DISK;
			MaterialTexture = AssetManager::loadTexture(directory.parent_path() / texturePath, loadConfig, settings);	// All the textures must be saved relative to this model's location.
		}

		// return the material texture.
		return MaterialTexture;

	}

} // MK