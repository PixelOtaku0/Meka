#include <Game/Game.hpp>
#include <iostream>

#include <input.hpp>
#include <scene.hpp>
#include <Game/Components.hpp>
#include <glad/glad.h>

static constexpr f64 PI = 3.1415926536;
static constexpr f64 Degree = (2.0f * PI) / 360;		// 1 degree in radians (0.01745329252)

static i32 Frame = 0;

static f64 Yaw   = -PI / 2.0;
static f64 Pitch = -PI / 4.0;



namespace MK {

	void GameLayer::OnAttach() {

		f32 vertices[] = {
			 0.0f,  0.0f, -2.0f,
			 0.0f,  1.0f, -2.0f,
			 1.0f,  1.0f, -2.0f,
			 1.0f,  0.0f, -2.0f
		};

		u32 indices[] = {
			0, 1, 2,
			2, 3, 0
		};

		m_vao.bind();

		m_vbo.setData(vertices, sizeof(vertices));
		m_vbo.setLayout({ AttribType::FLOAT3 });

		m_ibo.setData(indices, sizeof(indices));

		m_vao.unbind();

		// Create shader.
		m_shader.create_from_src(
			R"(
				#version 430 core

				layout (location = 0) in vec3 aPos;

				uniform mat4 u_MVP;
				uniform float u_Time;

				void main() {
					gl_Position = u_MVP * vec4(aPos, 1.0);
				}
			)",
			R"(
				#version 430 core

				layout (location = 0) out vec4 fragCol;

				void main() {
					fragCol = vec4(1.0, 0.0, 0.0, 1.0);
				}
			)");

		// Set up camera
		m_camera.asp = 1280.0f / 720.0f;
		m_camera.fov = PI / 6.0;
		m_camera.near_clip = 0.1f;
		m_camera.far_clip = 1000.0f;
		m_camera.delta = true;

	}
	void GameLayer::OnDetach() {

	}
	void GameLayer::OnUpdate(f32 dt) {

		// calculate VP matrix

		vec3 forward = glm::normalize(glm::vec3(cos(Pitch) * cos(Yaw), sin(Pitch), cos(Pitch) * sin(Yaw)));
		vec3 up = vec3(0.0f, 1.0f, 0.0f);
		vec3 right = glm::normalize(glm::cross(forward, up));

		vec3 position = vec3(0.0f, 2.0f, 0.0f);

		mat4 proj = m_camera.GetProj();
		mat4 view = glm::lookAt(position, position + forward, up);
		mat4 model = glm::translate(mat4(1.0f), vec3(-0.5f, 0.0f, 0.0f));
		mat4 MVP = proj * view * model;


		m_shader.bind();
		m_shader.SetMat4("u_MVP", MVP);

		m_vao.bind();
		m_ibo.bind();
		glPolygonMode(GL_FRONT, GL_LINE);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (const void*)0);

		m_vao.unbind();

	}

} // MK