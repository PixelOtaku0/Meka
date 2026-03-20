#pragma once

#include "config.hpp"
#include "camera.hpp"

namespace MK {

	// A point in space.
	struct Vertex3D {
		std::array<f32, 3> position = { 0.0f, 0.0f, 0.0f };
		std::array<f32, 3> normal = { 0.0f, 0.0f, 0.0f };
		std::array<f32, 2> uv = { 0.0f, 0.0f };

		Vertex3D() = default;
		Vertex3D(std::array<f32, 3> position, std::array<f32, 3> normal, std::array<f32, 2> uv);
	};


	// A structure representing a command to draw a single mesh.
	// struct DrawCmd {
	// 
	// };


	// A renderer for 3D models and meshes.
	class Renderer {
	public:
		Renderer() = default;

		void begin(const mat4& Proj, const mat4& View);		// begin render data collection for the frame.
		void end();											// end renderer data collection and draw.

		void submit(class Mesh& mesh);						// submit a mesh for rendering.
		void submit(class Model& model);					// submit a model for rendering.

	private:
		mat4 m_proj = mat4(1.0f);
		mat4 m_view = mat4(1.0f);
	};

} // MK