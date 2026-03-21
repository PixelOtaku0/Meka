
#include <model.hpp>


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
		ibo.setData(indices.data(), indices.size() * sizeof(Vertex3D));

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
			vertex.normal[0] = assimp_mesh->mNormals[i].x;
			vertex.normal[0] = assimp_mesh->mNormals[i].x;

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

		// Setup mesh
		mesh.setupMesh();

		// Debug
		std::cout << "Processed mesh \033[1;36m'" << assimp_mesh->mName.C_Str() << "'\033[0m:\n";

		// ~vertices
		std::cout << "    vertex count: \033[1;36m" << mesh.vertices.size() << "\033[0m\n";
		for (u64 i = 0; i < mesh.vertices.size(); i++) {

			std::cout << "        vertex[" << i << "]: ";
			Vertex3D& v = mesh.vertices[i];

			std::cout << "\033[1;31m" << v.position[0] << ", " << v.position[1] << ", " << v.position[2] << "\033[0m, ";
			std::cout << "\033[1;32m" << v.normal[0] << ", " << v.normal[1] << ", " << v.normal[2] << "\033[0m, ";
			std::cout << "\033[1;36m" << v.uv[0] << ", " << v.uv[1] << "\033[0m\n";
		}

		std::cout << std::endl;

		// ~indices
		std::cout << "    index count: \033[1;36m" << mesh.indices.size() << "\033[0m";
		for (u64 i = 0; i < mesh.indices.size(); i++) {

			if (i % 3 == 0) std::cout << "\n\t";
			std::cout << "\033[4" << (static_cast<u64>(i / 3) % 4) + 1 << "m" << mesh.indices[i] << " \033[0m";
		}
		std::cout << std::endl << std::endl;

		// Add Mesh
		meshes.push_back(mesh);
	}
	void Model::loadMaterialTextures(aiMaterial* assimp_material, aiTextureType type, str typeName) {
		// TODO: Load textures and stuff
	}

} // MK