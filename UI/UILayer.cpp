#include "UILayer.hpp"


// Flat color shader
const char* vertSrc1 = R"(
	#version 430 core
	layout (location = 0) in vec2 aPos;

	void main() {
		gl_Position = vec4(aPos.x, aPos.y, 0.0, 1.0);
	}
)";
const char* fragSrc1 = R"(
	#version 430 core
	layout (location = 0) out vec4 fragCol;

	void main() {
		fragCol = vec4(1.0, 0.0, 0.0, 1.0);
	}
)";

// Quad data
f32 vertices[] = {
	-0.5f, -0.5f,
	 0.5f, -0.5f,
	 0.5f,  0.5f,
	-0.5f,  0.5f,
};
u32 indices[] = {
	0, 1, 2,
	2, 3, 0
};

namespace MK {


	void UILayer::OnAttach() {

		// Setup GL objects
		m_vao.bind();

		m_vbo.bind();
		m_vbo.setData(vertices, sizeof(vertices));
		m_vbo.setLayout({
			AttribType::FLOAT2
		});

		m_ibo.bind();
		m_ibo.setData(indices, sizeof(indices));

		m_vao.unbind();

		// Create shader
		m_shader.create_from_src(vertSrc1, fragSrc1);


		// Create Widget Tree

		UIContext ui = UIContext();

		ui.beginFrame();

		ui.hbox();
			ui.panel({ 1.0f, 0.0f, 0.0f });
			ui.vbox();
				ui.panel({ 1.0f, 0.0f, 0.0f });
				ui.panel({ 0.0f, 1.0f, 0.0f });
				ui.panel({ 0.0f, 0.0f, 1.0f });
			ui.end();
		ui.end();

		ui.endFrame();
	}
	void UILayer::OnDetach() {
		m_ibo.del();
		m_vbo.del();
		m_vao.del();
	}
	void UILayer::OnUpdate(f32 dt) {

		std::vector<UIVert> verts = {
			{{ -0.5f, 0.0f }, { 0.0f, 0.0f }},
			{{  0.0f, 0.5f }, { 0.0f, 0.0f }},
			{{  0.5f, 0.0f }, { 0.0f, 0.0f }}
		};
		std::vector<u32> indices = {
			0, 1, 2
		};

		m_shader.bind();

		m_vao.bind();
		m_ibo.bind();
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)0);
		m_vao.unbind();

		m_renderer.draw(verts, indices);

	}

} // MK