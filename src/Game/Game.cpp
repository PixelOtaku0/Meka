#include <Game/Game.hpp>
#include <iostream>

#include <scene.hpp>
#include <Game/Components.hpp>
#include <glad/glad.h>


static u32 VAO = 0;
static u32 VBO = 0;
static u32 EBO = 0;


namespace MK {

	void GameLayer::OnAttach() {

		f32 vertices[] = {
			-0.5f, -0.5f,  0.0f,
			 0.5f, -0.5f,  0.0f,
			 0.0f,  0.5f,  0.0f
		};

		u32 indices[] = {
			0, 1, 2
		};

		m_vao.bind();

		m_vbo.setData(vertices, sizeof(vertices));
		m_vbo.setLayout({ AttribType::FLOAT3 });

		m_ibo.setData(indices, sizeof(indices));

		m_vao.unbind();


		/*
		glGenVertexArrays(1, &VAO);
		glBindVertexArray(VAO);

		glGenBuffers(1, &VBO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

		glGenBuffers(1, &EBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
		*/

		const char* vert_src = R"(
#version 430 core

layout (location = 0) in vec3 aPos;

void main() {
	gl_Position = vec4(aPos, 1.0);
}
		)";

		const char* frag_src = R"(
#version 430 core

layout (location = 0) out vec4 fragCol;

void main() {
	fragCol = vec4(1.0, 0.8, 0.2, 1.0);
}
		)";

		m_shader.create_from_src(vert_src, frag_src);

	}
	void GameLayer::OnDetach() {

	}
	void GameLayer::OnUpdate(f32 dt) {

		m_shader.bind();

		/*
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, 0);
		*/

		m_shader.bind();

		m_vao.bind();
		m_ibo.bind();
		glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, (const void*)0);

		m_vao.unbind();

	}

} // MK