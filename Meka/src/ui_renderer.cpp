#include <ui/ui_renderer.hpp>
#include <window.hpp>

// Flat color shader for the UI elements
const char* vertSrc = R"(
	#version 430 core
	layout (location = 0) in vec2 aPos;

	void main() {
		gl_Position = vec4(aPos.x, aPos.y, 0.0, 1.0);
	}
)";
const char* fragSrc = R"(
	#version 430 core
	layout (location = 0) out vec4 fragCol;

	void main() {
		fragCol = vec4(0.5, 0.6, 0.3, 1.0);
	}
)";

namespace MK {

	UIRenderer::UIRenderer() {

		// setup OpenGL objects.
		m_vao.bind();

		m_vbo.bind();
		m_vbo.setData(maxUIVertCnt * sizeof(UIVert));
		m_vbo.setLayout({
			AttribType::FLOAT2,
			AttribType::FLOAT2
		});

		m_ibo.bind();
		m_ibo.setData(maxUIIndexCnt * sizeof(u32));

		m_vao.unbind();

		// setup shader.
		m_shader.create_from_src(vertSrc, fragSrc);
	}
	UIRenderer::~UIRenderer() {
		// Delete OpenGL objects
		m_vao.del();
		m_vbo.del();
		m_ibo.del();
	}

	void UIRenderer::draw(std::vector<UIVert> vertices, std::vector<u32> indices) {

		// Bind OpenGL objects.
		m_vao.bind();
		m_vbo.bind();
		m_ibo.bind();

		// Upload Vertices and Indices
		m_vbo.updData(vertices.size() * sizeof(UIVert), vertices.data());
		m_ibo.updData(indices.size() * sizeof(u32), indices.data());

		// Draw the stuff.
		m_shader.bind();

		glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, (void*)0);

		m_vao.unbind();
	}

} // MK