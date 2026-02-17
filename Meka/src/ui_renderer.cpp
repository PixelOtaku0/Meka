#include <ui/ui_renderer.hpp>
#include <window.hpp>

// Flat color shader for the UI elements
const char* vertSrc = R"(
	#version 430 core
	layout (location = 0) in vec2 aPos;
	layout (location = 1) in vec2 aUV;
	layout (location = 2) in vec3 aCol;

	layout (location = 0) out vec2 UV;
	layout (location = 1) out vec3 Col;

	void main() {
		gl_Position = vec4(aPos.x, aPos.y, 0.0, 1.0);
		UV = aUV;
		Col = aCol;
	}
)";
const char* fragSrc = R"(
	#version 430 core

	layout (location = 0) in vec2 UV;
	layout (location = 1) in vec3 Col;

	layout (location = 0) out vec4 fragCol;

	void main() {
		fragCol = vec4(UV.x, 0.0, UV.y, 1.0);
	}
)";

namespace MK::UI {

	UIRenderer::UIRenderer() {

		// setup OpenGL objects.
		m_vao.bind();

		m_vbo.bind();
		m_vbo.setData(maxUIVertCnt * sizeof(UIVert));
		m_vbo.setLayout({
			AttribType::FLOAT2,
			AttribType::FLOAT2,
			AttribType::FLOAT3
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

	void UIRenderer::draw(UIFrame& frame) {

		// Bind OpenGL objects.
		m_vao.bind();
		m_vbo.bind();
		m_ibo.bind();

		// Upload Vertices and Indices
		m_vbo.updData(frame.vertCnt * sizeof(UIVert), frame.vertices.data());
		m_ibo.updData(frame.indexCnt * sizeof(u32), frame.indices.data());

		// Bind Shader, Draw, then Unbind vao
		m_shader.bind();
		glDrawElements(GL_TRIANGLES, frame.indexCnt, GL_UNSIGNED_INT, (void*)0);
		m_vao.unbind();
	}

} // MK