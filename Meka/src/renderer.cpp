#include <renderer.hpp>
#include <model.hpp>

namespace MK {

	// Vertex3D
	Vertex3D::Vertex3D(std::array<f32, 3> position, std::array<f32, 3> normal, std::array<f32, 2> uv)
		: position(position), normal(normal), uv(uv) {}

	// Renderer

	void Renderer::begin(const mat4& Proj, const mat4& View) {
		m_proj = Proj;
		m_view = View;
	}
	void Renderer::end() {

	}

	void Renderer::submit(Mesh& mesh) {

	}
	void Renderer::submit(Model& model) {

	}

} // MK