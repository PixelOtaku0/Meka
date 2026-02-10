#include <UI/UI.hpp>
#include <glad/glad.h>
#include <window.hpp>

namespace MK {

	void UILayer::OnAttach() {
		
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

		m_vao.bind();

		m_vbo.bind();
		m_vbo.setData(vertices, sizeof(vertices));
		m_vbo.setLayout({
			AttribType::FLOAT2
		});

		m_ibo.bind();
		m_ibo.setData(indices, sizeof(indices));

		m_vao.unbind();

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
				fragCol = vec4(1.0, 0.0, 0.0, 1.0);
			}
		)";

		m_shader.create_from_src(vertSrc, fragSrc);
	}
	void UILayer::OnDetach() {

		m_ibo.del();
		m_vbo.del();
		m_vao.del();
	}
	void UILayer::OnUpdate(f32 dt) {

		m_shader.bind();

		m_vao.bind();
		m_ibo.bind();
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)0);
		m_vao.unbind();

	}

} // MK