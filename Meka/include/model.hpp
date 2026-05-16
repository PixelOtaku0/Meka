#pragma once

#include "config.hpp"
#include "objects.hpp"
#include "asset_base.hpp"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

namespace MK {

	// A point in space with an X, Y, and Z coordinate plus some extra information.
	struct Vertex3D {
		std::array<f32, 3> position = { 0.0f, 0.0f, 0.0f };
		std::array<f32, 3> normal = { 0.0f, 0.0f, 0.0f };
		std::array<f32, 2> uv = { 0.0f, 0.0f };
		std::array<f32, 2> bary = { 0.0f, 0.0f };

		Vertex3D() = default;
		Vertex3D(std::array<f32, 3> position, std::array<f32, 3> normal, std::array<f32, 2> uv, std::array<f32, 2> barycentric);
	};
	

	// Contains the data related to a scene from a model file (glTF, glB, fbx, etc.)
	class Model;

	// Info needed to load a Model from disk.
	struct ModelLoadConfig {
		str modelPath = "";
	};



	// Material
	struct Material {
		vec3 ambient = vec3(1.0f);
		AssetHandle diffuse = {};
		AssetHandle specular = {};
		float shininess = 32.0f;
	};


	// Contains all the information needed to draw a mesh, this includes the vertices, indicies, textures, etc.
	class Mesh {
		friend class Model;
		friend class Renderer;
	public:
		Mesh() = default;
		Mesh(const Mesh&) = delete;
		Mesh& operator=(const Mesh&) = delete;
		Mesh(Mesh&&) = default;
		Mesh& operator=(Mesh&&) = default;

		void del();	// delete mesh data.

		// The material of the mesh.
		Material material = {};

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


	class Model : public Asset {
		friend class Renderer;
	public:
		Model() = default;
		~Model();

		// load scene data from a model file (glTF, glB, FBX, obj, etc.) from disk.
		static Ref<Model> Load(const ModelLoadConfig& loadConfig);

	// private:
		void processNode(aiNode* assimp_node, const aiScene* assimp_scene);													// Process a node from the scene heirachy
		void processMesh(aiMesh* assimp_mesh, const aiScene* assimp_scene);													// Process a mesh
		AssetHandle loadMaterialTextures(aiMaterial* assimp_material, aiTextureType type, const aiScene* assimp_scene);		// Load textures.
		
	// private:
		std::vector<Mesh> meshes;
		str directory = "";
	};

} // MK