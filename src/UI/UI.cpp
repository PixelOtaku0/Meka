#include <UI/UI.hpp>
#include <glad/glad.h>
#include <window.hpp>
#include <assets.hpp>

/*
* Note to self: This UI library should be super simple to make and use. I plan to only implement stuff like labels, buttons, and simple text.
* So basically, the thingy should be able to generate a bunch of vertex and index data ... that's it, the rest should be implemented by the host.
*/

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
	}
	void UILayer::OnDetach() {

		m_ibo.del();
		m_vbo.del();
		m_vao.del();
	}
	void UILayer::OnUpdate(f32 dt) {
		AssetManager::getShader("UI")->bind();

		m_vao.bind();
		m_ibo.bind();
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)0);
		m_vao.unbind();

	}

} // MK