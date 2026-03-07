#pragma once

#include "config.hpp"
#include "objects.hpp"
#include "shader.hpp"
#include "renderer.hpp"
#include <cgltf/cgltf.h>

namespace MK {

	// The drawable part of the model
	class Mesh {
	public:

		void mesh(std::vector<Vertex3D> v, std::vector<u32> i);				// generate the drawable mesh.
		void del();															// delete mesh data.

	//private:
		std::vector<Vertex3D> vertices;
		std::vector<u32> indices;

		VertexArray vao;
		VertexBuffer vbo;
		IndexBuffer ibo;
	};

	// conatains data loaded from a .glTF/.glB file and manages that data.
	class Model {
	public:

		bool loadModelData(const char* _path);								// load model data from a .glTF/.glB file
		void deleteModelData();												// delete model data

		std::vector<Mesh> meshes;
	private:
		void visitNode(cgltf_node* node);
		void processNode(cgltf_node* node);
	};

} // MK