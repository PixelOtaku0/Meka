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
			1, 2, 3
		};

		glGenVertexArrays(1, &VAO);
		glBindVertexArray(VAO);

		glGenBuffers(1, &VBO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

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
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		/*
		m_vao.bind();
		m_shader.bind();

		glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, (const void*)0);

		m_vao.unbind();
		*/

	}

} // MK