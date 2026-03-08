#pragma once

#include "config.hpp"
#include "camera.hpp"
#include "model.hpp"

namespace MK {

	// A point in space.
	struct Vertex3D {
		std::array<f32, 3> position = { 0.0f, 0.0f, 0.0f };
		std::array<f32, 3> normal = { 0.0f, 0.0f, 0.0f };

		Vertex3D() = default;
		Vertex3D(std::array<f32, 3> position, std::array<f32, 3> normal);
	};


	// A structure representing a command to draw a single mesh.
	struct DrawCmd {

	};


	// A renderer for 3D models and meshes.
	class Renderer {
	public:

		void begin(const mat4& Proj, const mat4& View);		// begin render data collection for the frame.
		void end();											// end renderer data collection and draw.

		void submit(const Mesh& model);						// submit a mesh for rendering.
		void submit(const Model& model);					// submit a model for rendering.

	private:

	private:
		mat4 m_proj;
		mat4 m_view;

	};

} // MK