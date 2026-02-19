#include "UILayer.hpp"

static f32 frame = 0.0f;

static bool Nope = false;

// Flat color shader for the Font
const char* vertSrc2 = R"(
	#version 430 core
	layout (location = 0) in vec2 aPos;
	layout (location = 1) in vec2 aUV;

	layout (location = 0) out vec2 UV;

	uniform mat4 u_P;

	void main() {
		gl_Position = vec4(aPos.x, -aPos.y, 0.0, 1.0);
		UV = aUV;
	}
)";
const char* fragSrc2 = R"(
	#version 430 core

	layout (location = 0) in vec2 UV;

	layout (location = 0) out vec4 fragCol;

	uniform sampler2D u_Font;

	void main() {
		float r = texture(u_Font, UV).r;
		fragCol = vec4(r, r, r, 1.0);
	}
)";

namespace MK {


	void UILayer::OnAttach() {

		// Load font
		if (!m_font.load("C:/Dev/Meka/assets/fonts/whitrabt.ttf", 18)) {
			std::cout << "\n\033[31mFAILED TO LOAD FONT!!! \033[0m\n";
			Nope = true;
		}

		UI::Glyph g = m_font.getGlyph('?');

		// ...
		f32 verts[] = {
			-0.05f, -0.05f,		g.uv0.x, g.uv0.y,
			 0.05f, -0.05f,		g.uv1.x, g.uv0.y,
			 0.05f,  0.05f,		g.uv1.x, g.uv1.y,
			-0.05f,  0.05f,		g.uv0.x, g.uv1.y,
		};
		u32 indices[] = {
			0, 1, 2,
			2, 3, 0
		};

		// set up OpenGL objects.
		m_vao.bind();

		m_vbo.bind();
		m_vbo.setData(verts, sizeof(verts));
		m_vbo.setLayout({
			AttribType::FLOAT2,
			AttribType::FLOAT2
		});

		m_ibo.bind();
		m_ibo.setData(indices, sizeof(indices));

		m_vao.unbind();

		// create shader.
		m_shader.create_from_src(vertSrc2, fragSrc2);
		
	}
	void UILayer::OnDetach() {
		m_font.del();
		m_ibo.del();
		m_vbo.del();
		m_vao.del();
	}
	void UILayer::OnUpdate(f32 dt) {

		if (!Nope) {
			// Compute Projection Matrix
			mat4 proj = glm::ortho(0.0f, 800.0f, 800.0f, 0.0f);

			m_shader.bind();
			m_shader.SetMat4("u_P", proj);
			m_shader.SetTexture("u_Font", m_font.getAtlasTexture()->id, 0);

			m_vao.bind();
			m_ibo.bind();
			glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)0);
			m_vao.unbind();

		}

	}

} // MK




/*
		frame += 0.1 * dt;

		Rect r = { 0.5f, 0.0f, 1.0f, 1.0f };
		r.pos.y = frame;

		UI::UIContext ui;
		UI::UIFrame frame;

		ui.beginFrame({ -1.0f, -1.0f, 2.0f, 2.0f });

		ui.hbox();
			ui.panel({ 1.0f, 0.0f, 0.0f });
			ui.end();
			ui.panel({ 0.0f, 1.0f, 0.0f });
			ui.end();
			ui.panel({ 0.0f, 0.0f, 1.0f });
			ui.end();
			ui.overlay(r, {0.5f, 0.6f, 0.7f});
			ui.end();
		ui.end();

		ui.endFrame(frame);
		m_renderer.draw(frame);
		*/