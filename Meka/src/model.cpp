
#include <utils.hpp>

#include <model.hpp>
#include <graphics/texture.hpp>
#include <systems/assetManager.hpp>


namespace mk {

	Ref<Material> Material::Create(const MaterialCreateConfig& createConfig) {
		Ref<Material> material = MakeRef<Material>();

		material->pipeline				= createConfig.pipeline;

		material->reflectance			= createConfig.reflectance;
		material->opacity				= createConfig.opacity;
		material->specularPower 		= createConfig.specularPower;
		material->IOR					= createConfig.IOR;
		material->metallic				= createConfig.metallic;
		material->roughness				= createConfig.roughness;
		material->bumpIntensity 		= createConfig.bumpIntensity;
		material->specularScale 		= createConfig.specularScale;
		material->alphaThreshold		= createConfig.alphaThreshold;

		material->ambientTexture		= createConfig.ambientTexture;
		material->emissiveTexture		= createConfig.emissiveTexture;
		material->diffuseTexture		= createConfig.diffuseTexture;
		material->specularTexture		= createConfig.specularTexture;
		material->specularPowerTexture	= createConfig.specularPowerTexture;
		material->normalTexture			= createConfig.normalTexture;
		material->bumpTexture			= createConfig.bumpTexture;
		material->opacityTexture		= createConfig.opacityTexture;

		material->ambientColor			= createConfig.ambientColor;
		material->emissiveColor			= createConfig.emissiveColor;
		material->diffuseColor			= createConfig.diffuseColor;
		material->specularColor			= createConfig.specularColor;

		return material;
	}

	// Mesh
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



	// Model
	Model::~Model() {

	}
	Ref<Model> Model::Load(path modelPath, const ModelLoadConfig& loadConfig) {

		// Create importer
		Scoped<Assimp::Importer> importer = MakeScoped<Assimp::Importer>();
		const aiScene* scene = importer->ReadFile(modelPath.string(), aiProcessPreset_TargetRealtime_Fast);

		// Check if the model was loaded successfully.
		if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
			ASSERT(0, "Failed to load scene from the file: '" + modelPath.string() + "'\n[Assimp] " + importer->GetErrorString());

		// Process root node and recursively process children.
		Ref<Model> model = MakeRef<Model>();
		model->processNode(modelPath, scene->mRootNode, scene);

		// return model
		return model;
	}

	void Model::processNode(path directory, aiNode* assimp_node, const aiScene* assimp_scene) {

		// if the current node has any meshes, process then add them.
		for (unsigned int i = 0; i < assimp_node->mNumMeshes; i++) {
			processMesh(directory, assimp_scene->mMeshes[assimp_node->mMeshes[i]], assimp_scene);
		};

		// Process children of Meshes
		for (unsigned int i = 0; i < assimp_node->mNumChildren; i++) {
			processNode(directory, assimp_node->mChildren[i], assimp_scene);
		};
	}

	void Model::processMesh(path directory, aiMesh* assimp_mesh, const aiScene* assimp_scene) {

		Mesh mesh = {};

		// Get Vertices.
		for (u64 i = 0; i < assimp_mesh->mNumVertices; i++) {
			
			Vertex3D vertex = {};

			// Position
			vertex.position[0] = assimp_mesh->mVertices[i].x;
			vertex.position[1] = assimp_mesh->mVertices[i].y;
			vertex.position[2] = assimp_mesh->mVertices[i].z;

			// Some meshes do not have these. TODO: All I really need are the normals and the tangents, the bitangents can be calculated in the vertex shader
			if (assimp_mesh->mTangents && assimp_mesh->mBitangents && assimp_mesh->mNormals) {

				// Tangent
				vertex.tangent[0] = assimp_mesh->mTangents[i].x;
				vertex.tangent[1] = assimp_mesh->mTangents[i].y;
				vertex.tangent[2] = assimp_mesh->mTangents[i].z;
				
				// Bitangent
				vertex.bitangent[0] = assimp_mesh->mBitangents[i].x;
				vertex.bitangent[1] = assimp_mesh->mBitangents[i].y;
				vertex.bitangent[2] = assimp_mesh->mBitangents[i].z;
	
				// Normal
				vertex.normal[0] = assimp_mesh->mNormals[i].x;
				vertex.normal[1] = assimp_mesh->mNormals[i].y;
				vertex.normal[2] = assimp_mesh->mNormals[i].z;

			}

			// UV
			vertex.uv[0] = (assimp_mesh->mTextureCoords[0]) ? assimp_mesh->mTextureCoords[0][i].x : 0.0f;
			vertex.uv[1] = (assimp_mesh->mTextureCoords[0]) ? assimp_mesh->mTextureCoords[0][i].y : 0.0f;
			
			// Add vertex to mesh
			mesh.vertices.push_back(vertex);
		}

		// Get Indices
    	for ( unsigned int i = 0; i < assimp_mesh->mNumFaces; i++ ) {
        	aiFace face = assimp_mesh->mFaces[i];

        	for ( unsigned int j = 0; j < face.mNumIndices; j++ ) {
            	mesh.indices.push_back( face.mIndices[j] );
        	};
    	};

		// Get Materials
		if (assimp_mesh->mMaterialIndex >= 0) {
			aiMaterial* assimp_material = assimp_scene->mMaterials[assimp_mesh->mMaterialIndex];

			mesh.material = AssetManager::makeMaterial(directory / "material", {});
			Ref<Material> material = AssetManager::getMaterial(mesh.material);

			material->ambientTexture		= loadMaterialTextures(directory, assimp_material, aiTextureType_AMBIENT, assimp_scene);
			material->emissiveTexture		= loadMaterialTextures(directory, assimp_material, aiTextureType_EMISSIVE, assimp_scene);
			material->diffuseTexture		= loadMaterialTextures(directory, assimp_material, aiTextureType_DIFFUSE, assimp_scene);
			material->specularTexture		= loadMaterialTextures(directory, assimp_material, aiTextureType_SPECULAR, assimp_scene);
			material->specularPowerTexture	= loadMaterialTextures(directory, assimp_material, aiTextureType_SHININESS, assimp_scene);
			material->normalTexture			= loadMaterialTextures(directory, assimp_material, aiTextureType_NORMALS, assimp_scene);
			material->bumpTexture			= loadMaterialTextures(directory, assimp_material, aiTextureType_HEIGHT, assimp_scene);
			material->opacityTexture		= loadMaterialTextures(directory, assimp_material, aiTextureType_OPACITY, assimp_scene);
		};

		// Setup mesh
		mesh.setupMesh();
		meshes[assimp_mesh->mName.C_Str()] = std::move(mesh);
	}
	AssetHandle Model::loadMaterialTextures(path directory, aiMaterial* assimp_material, aiTextureType type, const aiScene* assimp_scene) {

		// Just return the default white texture handle if there is no material texture of this type.
		if (assimp_material->GetTextureCount(type) < 1) return AssetManager::getDefaultTexture();

		// Get the first material texture of this type.
		AssetHandle MaterialTexture = {};
		aiString tex;
		assimp_material->GetTexture(type, 0, &tex);

		// Get the texturePath / reference
		const char* texturePath = tex.C_Str();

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

} // mk