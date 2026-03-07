#pragma once

#include "config.hpp"

namespace MK {

	// A point in space.
	struct Vertex3D {
		std::array<f32, 3> position = { 0.0f, 0.0f, 0.0f };
		std::array<f32, 3> normal = { 0.0f, 0.0f, 0.0f };

		Vertex3D() = default;
		Vertex3D(std::array<f32, 3> position, std::array<f32, 3> normal);
	};


	// A renderer for 3D models and meshes.
	class Renderer {
	public:

	private:
	};

} // MK