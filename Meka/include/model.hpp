#pragma once

#include "config.hpp"
#include "objects.hpp"

#include "asset_base.hpp"
#include "assets.hpp"

#include "renderer.hpp"


namespace MK {

	struct ModelLoadConfig {
		str modelPath = "";
	};
	struct MeshCreateConfig {
		std::vector<Vertex3D> vertices;
		std::vector<u32> indices;
		std::vector<AssetHandle> textures;
	};

	// The drawable part of the model
	class Mesh: public Asset {
		friend class Renderer;
	public:
		Mesh() = default;
		~Mesh();

		// create a mesh.
		static Ref<Mesh> Create(const MeshCreateConfig& createConfig);

		void mesh(std::vector<Vertex3D> v, std::vector<u32> i);				// generate the drawable mesh.
		void del();															// delete mesh data.

	private:
		std::vector<Vertex3D> vertices;
		std::vector<u32> indices;
		std::vector<AssetHandle> textures;

		// OpenGL wrappers
		VertexArray vao;
		VertexBuffer vbo;
		IndexBuffer ibo;
	};

	// conatains data loaded from a .glTF/.glB file and manages that data.
	class Model: public Asset {
	public:
		Model() = default;
		~Model();

		// load model (glTF, glB, FBX, obj, etc.) from disk.
		static Ref<Model> Load(const ModelLoadConfig& loadConfig);

	private:
		void visitNode(cgltf_node* node);
		void processNode(cgltf_node* node);
		
	private:
		std::vector<Ref<Mesh>> meshes;
	};

} // MK