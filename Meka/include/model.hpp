#pragma once

#include "core.hpp"
#include "asset_base.hpp"
#include "material.hpp"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "graphics/vertexArray.hpp"
#include "graphics/buffer.hpp"

namespace MK {

	// Contains the data related to a scene from a model file (glTF, glB, fbx, etc.)
	class Model;

	// Info needed to load a Model from disk.
	struct ModelLoadConfig {

	};

	// A point in space with an X, Y, and Z coordinate plus some extra information.
	struct Vertex3D {
		std::array<f32, 3> position = { 0.0f, 0.0f, 0.0f };
		std::array<f32, 3> normal = { 0.0f, 0.0f, 0.0f };
		std::array<f32, 2> uv = { 0.0f, 0.0f };
		std::array<f32, 2> bary = { 0.0f, 0.0f };

		Vertex3D() = default;
		Vertex3D(std::array<f32, 3> position, std::array<f32, 3> normal, std::array<f32, 2> uv, std::array<f32, 2> barycentric);
	};

	// Contains all the information needed to draw a mesh, this includes the vertices, indicies, textures, etc.
	class Mesh {
		friend class Model;
		friend class Renderer;
	public:
		Mesh() = default;
		~Mesh() = default;
        
        Mesh(const Mesh&) = delete;
        Mesh& operator=(const Mesh&) = delete;

        Mesh(Mesh&& other) noexcept = default;
        Mesh& operator=(Mesh&& other) noexcept = default;

		// The material of the mesh.
		AssetHandle material = {};

	private:
		void setupMesh();

	private:
		std::vector<Vertex3D> vertices;
		std::vector<u32> indices;
		std::vector<AssetHandle> textures;

		// OpenGL wrappers
		_VertexArray vao;
		_VertexBuffer vbo;
		_IndexBuffer ibo;
	};


	class Model : public Asset {
		friend class Renderer;
	public:
		Model() = default;
		~Model();

		// load scene data from a model file (glTF, glB, FBX, obj, etc.) from disk.
		static Ref<Model> Load(path modelPath, const ModelLoadConfig& loadConfig);

		std::unordered_map<str, Mesh>& getMeshes() { return meshes; }

	private:
		void processNode(aiNode* assimp_node, const aiScene* assimp_scene);													// Process a node from the scene heirachy
		void processMesh(aiMesh* assimp_mesh, const aiScene* assimp_scene);													// Process a mesh
		AssetHandle loadMaterialTextures(aiMaterial* assimp_material, aiTextureType type, const aiScene* assimp_scene);		// Load textures.
		
	private:
		std::unordered_map<str, Mesh> meshes;
		path directory = "";
	};

} // MK