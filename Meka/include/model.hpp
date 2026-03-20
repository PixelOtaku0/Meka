#pragma once

#include "config.hpp"
#include "objects.hpp"
#include "renderer.hpp"

#include "asset_base.hpp"
#include "assets.hpp"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

namespace MK {

	class Model;

	struct ModelLoadConfig {
		str modelPath = "";
	};

	// The drawable part of the model
	class Mesh {
		friend class Model;
		friend class Renderer;
	public:
		Mesh() = default;

		// delete mesh data.
		void del();

	// private:
		void setupMesh();

	// private:
		std::vector<Vertex3D> vertices;
		std::vector<u32> indices;
		std::vector<AssetHandle> textures;

		// OpenGL wrappers
		VertexBuffer vbo;
		IndexBuffer ibo;
		VertexArray vao;
	};

	// conatains data loaded from a .glTF/.glB file and manages that data.
	class Model: public Asset {
		friend class Renderer;
	public:
		Model() = default;
		~Model();

		// load model (glTF, glB, FBX, obj, etc.) from disk.
		static Ref<Model> Load(const ModelLoadConfig& loadConfig);

	// private:
		void processNode(aiNode* assimp_node, const aiScene* assimp_scene);															// Process a node from the scene heirachy
		void processMesh(aiMesh* assimp_mesh, const aiScene* assimp_scene);															// Process a mesh
		void loadMaterialTextures(aiMaterial* assimp_material, aiTextureType type, std::string typeName);										// Load textures.
		
	// private:
		std::vector<Mesh> meshes;
	};

} // MK