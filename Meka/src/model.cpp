
#include <assets.hpp>
#include <model.hpp>
#include <texture.hpp>


namespace MK {

	// Mesh
	void Mesh::del() {
		std::cout << "\033[31mDeleting mesh!\033[0m\n";
		ibo.del();
		vbo.del();
		vao.del();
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
		for (auto& mesh : meshes) mesh.del();
	}

	Ref<Model> Model::Load(const ModelLoadConfig& loadConfig) {

		// Create importer
		Scoped<Assimp::Importer> importer = MakeScoped<Assimp::Importer>();
		const aiScene* scene = importer->ReadFile(loadConfig.modelPath, aiProcess_Triangulate);

		// Check if the model was loaded successfully.
		if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
			m_assert(0, "Failed to load scene from the file: '" + loadConfig.modelPath + "'\n[Assimp] " + importer->GetErrorString());

		// Process root node and recursively process children.
		std::cout << "\nLoading mesh ...\n";
		Ref<Model> model = MakeRef<Model>();
		model->directory = loadConfig.modelPath;
		model->processNode(scene->mRootNode, scene);
		std::cout << "Successfully loaded mesh: \033[32m'" << loadConfig.modelPath << "'\033[0m\n";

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

		// Process Vertex positions, Indices and TexCoords
		for (unsigned int i = 0; i < assimp_mesh->mNumVertices; i++) {

			Vertex3D vertex = {};

			// Get Vertex Position
			vertex.position[0] = assimp_mesh->mVertices[i].x;
			vertex.position[1] = assimp_mesh->mVertices[i].y;
			vertex.position[2] = assimp_mesh->mVertices[i].z;

			// Get Normal
			vertex.normal[0] = assimp_mesh->mNormals[i].x;
			vertex.normal[1] = assimp_mesh->mNormals[i].y;
			vertex.normal[2] = assimp_mesh->mNormals[i].z;

			// Get TexCoord
			if (assimp_mesh->mTextureCoords[0]) {
				vertex.uv[0] = assimp_mesh->mTextureCoords[0][i].x;
				vertex.uv[1] = assimp_mesh->mTextureCoords[0][i].y;
			}

			// Add Vertex to VerticesArray
			mesh.vertices.push_back(vertex);
		};

		// Process Indices
		for (unsigned int i = 0; i < assimp_mesh->mNumFaces; i++) {
			aiFace face = assimp_mesh->mFaces[i];

			// Every face is guaranteed to have 3 indicies because we triangulated the mesh while loading.
			for (unsigned int j = 0; j < face.mNumIndices; j++) mesh.indices.push_back(face.mIndices[j]);
		};

		// Process Materials
		if (assimp_mesh->mMaterialIndex >= 0) {
			aiMaterial* assimp_material = assimp_scene->mMaterials[assimp_mesh->mMaterialIndex];

			mesh.material.diffuse = loadMaterialTextures(assimp_material, aiTextureType_DIFFUSE, assimp_scene);
			mesh.material.specular = loadMaterialTextures(assimp_material, aiTextureType_SPECULAR, assimp_scene);
		};

		// Setup mesh
		mesh.setupMesh();

		// Debug

		/*
		std::cout << "Vertex3D vertices[] = {\n";
		for (u64 i = 0; i < mesh.vertices.size(); i++) {
			std::cout << "Vertex3D( {" << mesh.vertices[i].position[0] << ", " << mesh.vertices[i].position[1] << ", " << mesh.vertices[i].position[2] << "}, {" << mesh.vertices[i].normal[0] << ", " << mesh.vertices[i].normal[1] << ", " << mesh.vertices[i].normal[2] << "}, {" << mesh.vertices[i].uv[0] << ", " << mesh.vertices[i].normal[1] << "} ),\n";
		}
		std::cout << "};\n\n";

		std::cout << "u32 indices[] = {\n";
		for (u64 i = 0; i < mesh.indices.size(); i++) {
			std::cout << mesh.indices[i] << "," << (((i+1)%4 == 0)? "\n" : " ");
		}
		std::cout << "};\n";
		*/

		// Add Mesh to MeshArray
		meshes.push_back(mesh);
	}
	AssetHandle Model::loadMaterialTextures(aiMaterial* assimp_material, aiTextureType type, const aiScene* assimp_scene) {
		// I'm only gonna be working with a single diffuse, specular, etc. texture per material.

		// Just return the default white texture handle if there is no material texture of this type.
		if (assimp_material->GetTextureCount(type) < 1) return AssetManager::getHandle("white");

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

		// Load the texture either from disk or from memory.
		if (texturePath[0] == '*') {
			const aiTexture* embeddedTexture = assimp_scene->GetEmbeddedTexture(texturePath);

			// Compressed binary image data e.g. png, jpeg, etc.
			if (embeddedTexture->mHeight == 0) {

				TextureLoadConfig loadConfig = {};
				loadConfig.type = TextureLoadType::MEMORY;
				loadConfig.imagePtr = (const u8*)embeddedTexture->pcData;
				loadConfig.imageDataSize = embeddedTexture->mWidth;

				MaterialTexture = AssetManager::loadTexture(directory + "_" + embeddedTexture->mFilename.C_Str(), loadConfig, settings);
			}

			// Uncompressed/raw image binary data
			else {
				m_assert(0, "uncompressed binary data not supported yet");		// TODO: Find a way to extract the channel count from the embedded texture.
			}

		}
		else {

			// Load texture from disk.
			TextureLoadConfig loadConfig = {};
			loadConfig.type = TextureLoadType::DISK;
			loadConfig.imagePath = texturePath;

			MaterialTexture = AssetManager::loadTexture(directory + "_" + texturePath, loadConfig, settings);
		}

		// return the material texture.
		return MaterialTexture;

	}

} // MK