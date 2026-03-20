
#include <model.hpp>


namespace MK {

	// Mesh
	void Mesh::del() {
		std::cout << "deleting mesh!\n";
		ibo.del();
		vbo.del();
		vao.del();
	}

	void Mesh::setupMesh() {

		// bind vertex array.
		vao.bind();

		// bind and setup vertex buffer.
		vbo.bind();
		vbo.setData(
			vertices.data(),
			vertices.size() * sizeof(Vertex3D)
		);
		vbo.setLayout({
			AttribType::FLOAT3,
			AttribType::FLOAT3,
			AttribType::FLOAT2
		});

		// bind and setup index buffer.
		ibo.bind();
		ibo.setData(
			indices.data(),
			indices.size() * sizeof(Vertex3D)
		);

		// unbind vertex array.
		vao.unbind();
	}



	// Model
	Model::~Model() {
		std::cout << "destroying model!\n";
		for (auto& mesh : meshes) mesh.del();
	}

	Ref<Model> Model::Load(const ModelLoadConfig& loadConfig) {

		// Create importer
		Scoped<Assimp::Importer> importer = MakeScoped<Assimp::Importer>();
		const aiScene* scene = importer->ReadFile(loadConfig.modelPath, aiProcess_Triangulate);

		// Check if the model was loaded successfully.
		if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
			m_assert(0, "Failed to load mesh: '" + loadConfig.modelPath + "'\n[Assimp] " + importer->GetErrorString());

		// Process root node and recursively process children.
		Ref<Model> model = MakeRef<Model>();
		model->processNode(scene->mRootNode, scene);

		// return model
		std::cout << "successfully loaded mesh: \033[32m'" << loadConfig.modelPath << "'\033[0m\n";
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
		std::cout << "processing mesh ..." << std::endl;

		Mesh mesh = {};

		// Process Vertex positions, Indices and TexCoords
		for (unsigned int i = 0; i < assimp_mesh->mNumVertices; i++) {

			Vertex3D vertex = {};

			// Get Vertex Position
			std::cout << "position: [" << assimp_mesh->mVertices[i].x << ", " << assimp_mesh->mVertices[i].y << ", " << assimp_mesh->mVertices[i].z << "]\n";
			vertex.position[0] = assimp_mesh->mVertices[i].x;
			vertex.position[1] = assimp_mesh->mVertices[i].y;
			vertex.position[2] = assimp_mesh->mVertices[i].z;

			// Get Normal
			std::cout << "normal: [" << assimp_mesh->mNormals[i].x << ", " << assimp_mesh->mNormals[i].y << ", " << assimp_mesh->mNormals[i].z << "]\n";
			vertex.normal[0] = assimp_mesh->mNormals[i].x;
			vertex.normal[0] = assimp_mesh->mNormals[i].x;
			vertex.normal[0] = assimp_mesh->mNormals[i].x;

			// Get TexCoord
			if (assimp_mesh->mTextureCoords[0]) {
				std::cout << "texcoord: [" << assimp_mesh->mTextureCoords[0][i].x << ", " << assimp_mesh->mTextureCoords[0][i].y << "]\n";
				vertex.uv[0] = assimp_mesh->mTextureCoords[0][i].x;
				vertex.uv[1] = assimp_mesh->mTextureCoords[0][i].y;
			}

			// Add Vertex to VerticesArray
			mesh.vertices.push_back(vertex);
		};

		std::cout << std::endl;

		// Process Indices
		std::cout << "indices: [\n";
		for (unsigned int i = 0; i < assimp_mesh->mNumFaces; i++) {
			aiFace face = assimp_mesh->mFaces[i];

			for (unsigned int j = 0; j < face.mNumIndices; j++) {
				std::cout << face.mIndices[j] << ", ";
				mesh.indices.push_back(face.mIndices[j]);
			};
			std::cout << "\n";
		};
		std::cout << "]\n";

		// Process Materials
		/*
		if (mesh->mMaterialIndex >= 0) {
			aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

			// Load Diffuse Maps
			std::vector<Texture> diffuseMaps = loadMaterialTextures(material, aiTextureType_DIFFUSE, "texture_diffuse");
			textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());

			// Load Diffuse Maps
			std::vector<Texture> specularMaps = loadMaterialTextures(material, aiTextureType_SPECULAR, "texture_specular");
			textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());
		};
		*/

		// Add Mesh
		meshes.push_back(mesh);
	}
	void Model::loadMaterialTextures(aiMaterial* assimp_material, aiTextureType type, std::string typeName) {

	}

} // MK