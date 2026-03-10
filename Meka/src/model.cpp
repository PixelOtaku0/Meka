#define CGLTF_IMPLEMENTATION
#include <model.hpp>

namespace MK {

	void Mesh::mesh(std::vector<Vertex3D> v, std::vector<u32> i) {

		// get data.
		vertices = v;
		indices = i;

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
		});

		// bind and setup index buffer.
		ibo.bind();
		ibo.setData(
			indices.data(),
			indices.size() * sizeof(Vertex3D)
		);

		// unbind vertex array.
		vao.unbind();

		std::cout << "Mesh Created\n";
	}
	void Mesh::del() {
		std::cout << "Deleting Mesh!\n";
		ibo.del();
		vbo.del();
		vao.del();
	}

	bool Model::loadModelData(const char* path) {

		// initialize cgltf stuff.
		cgltf_options opts = {};
		cgltf_data* data = nullptr;
		cgltf_result result = cgltf_parse_file(&opts, path, &data);

		// check for errors.
		if (result != cgltf_result_success) {
			std::cout << "failed to parse the file: " << path << std::endl;
			return false;
		}

		// load the buffers from the glTF/glB file.
		result = cgltf_load_buffers(&opts, data, path);
		if (result != cgltf_result_success) {
			std::cout << "failed to load buffers from the file: " << path << std::endl;
			cgltf_free(data);
			return false;
		}

		std::cout << "loading model from: " << path << std::endl;

		// recursively vist all the nodes as well as their children.
		for (u64 i = 0; i < data->nodes_count; i++) visitNode(&data->nodes[i]);

		// free data.
		cgltf_free(data);
		return true;

	}
	void Model::deleteModelData() {
		for (auto& mesh : meshes) {
			mesh.del();
		}
		meshes.clear();
	}

	void Model::visitNode(cgltf_node* node) {

		// process this node
		processNode(node);

		// process all of the node's children
		for (u64 i = 0; i < node->children_count; i++) {
			visitNode(node->children[i]);
		}
	}
	void Model::processNode(cgltf_node* node) {

		// check if the node is pointing to a mesh.
		if (node->mesh) {
			cgltf_mesh* mesh = node->mesh;

			// create the vertex and index arrays.
			std::vector<Vertex3D> vertices;
			std::vector<u32> indices;

			// iterate over all primitives (triangles in most if not all cases) in the mesh.
			for (u64 i = 0; i < mesh->primitives_count; i++) {
				cgltf_primitive primitive = mesh->primitives[i];

				// get the vertex data
				for (u64 j = 0; j < primitive.attributes_count; j++) {
					cgltf_attribute attribute = primitive.attributes[j];
					cgltf_accessor* accessor = attribute.data;

					// resize vertices array
					i32 count = accessor->count;
					vertices.resize(count);

					// get the positions.
					if (attribute.type == cgltf_attribute_type_position) {
						for (u64 k = 0; k < count; k++) {
							cgltf_accessor_read_float(accessor, k, &(vertices[k].position[0]), 3);
						}
					}

					// get the normals.
					if (attribute.type == cgltf_attribute_type_normal) {
						for (u64 k = 0; k < count; k++) {
							cgltf_accessor_read_float(accessor, k, &(vertices[k].normal[0]), 3);
						}
					}
				}

				// get index data, if it exists
				cgltf_accessor* accessor = primitive.indices;
				if (accessor) {

					// resize indices array
					i32 count = accessor->count;
					indices.resize(count);

					// get the indices
					for (u64 j = 0; j < count; j++) {
						indices[j] = cgltf_accessor_read_index(accessor, j);
					}
				}
			}

			/*
			std::cout << "current mesh: mesh_" << meshes.size() << std::endl;

			std::cout << "vertices[" << vertices.size() << "] = ";
			for (auto& i : vertices) std::cout << "(" << i.position[0] << "," << i.position[1] << "," << i.position[2] << " " << i.normal[0] << "," << ") ";
			std::cout << "\n\n";

			std::cout << "indices[" << indices.size() << "] = ";
			for (auto& i : indices) std::cout << i << " ";
			std::cout << "\n\n";
			*/

			// create mesh
			Mesh m = {};
			m.mesh(vertices, indices);
			meshes.push_back(m);
		}
	}

} // MK