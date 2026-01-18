#include <Game/Game.hpp>
#include <iostream>

#include <input.hpp>
#include <scene.hpp>
#include <Game/Components.hpp>
#include <glad/glad.h>

static constexpr f64 PI = 3.1415926536;
static constexpr f64 Degree = (2.0f * PI) / 360;		// 1 degree in radians (0.01745329252)
static constexpr f64 CamSensitivity = 0.5;

static f32 Speed = 5.0f;

static f64 Yaw   = -PI / 2.0;
static f64 Pitch = 0.0;
static vec3 CamPos = { 0.0f, 0.0f, 0.0f };

static vec2 OldMousePos = { 0.0f, 0.0f };
static vec2 MouseDelta = { 0.0f, 0.0f };

static vec3 Pos = { 0.0f, 0.0f, 0.0f };

static bool ShiftLockEnabled = false;



namespace MK {

	void GameLayer::OnAttach() {

		/*
		f32 vertices[] = {
			//    vertices                normals                uv

			// +X
			 1.0f,  0.0f,  0.0f,     1.0f,  0.0f,  0.0f,     0.0f,  0.0f,
			 1.0f,  1.0f,  0.0f,     1.0f,  0.0f,  0.0f,     0.0f,  1.0f,
			 1.0f,  1.0f,  1.0f,     1.0f,  0.0f,  0.0f,     1.0f,  1.0f,
			 1.0f,  0.0f,  1.0f,     1.0f,  0.0f,  0.0f,     1.0f,  0.0f,
			
			// -X
			 0.0f,  0.0f,  1.0f,    -1.0f,  0.0f,  0.0f,     0.0f,  0.0f,
			 0.0f,  1.0f,  1.0f,    -1.0f,  0.0f,  0.0f,     0.0f,  1.0f,
			 0.0f,  1.0f,  0.0f,    -1.0f,  0.0f,  0.0f,     1.0f,  1.0f,
			 0.0f,  0.0f,  0.0f,    -1.0f,  0.0f,  0.0f,     1.0f,  0.0f,
			
			// +Y
			 0.0f,  1.0f,  1.0f,     0.0f,  1.0f,  0.0f,     0.0f,  0.0f,
			 1.0f,  1.0f,  1.0f,     0.0f,  1.0f,  0.0f,     0.0f,  1.0f,
			 1.0f,  1.0f,  0.0f,     0.0f,  1.0f,  0.0f,     1.0f,  1.0f,
			 1.0f,  1.0f,  0.0f,     0.0f,  1.0f,  0.0f,     1.0f,  0.0f,
			
			// -Y
			 1.0f,  0.0f,  0.0f,     0.0f, -1.0f,  0.0f,     0.0f,  0.0f,
			 1.0f,  0.0f,  0.0f,     0.0f, -1.0f,  0.0f,     0.0f,  1.0f,
			 0.0f,  0.0f,  1.0f,     0.0f, -1.0f,  0.0f,     1.0f,  1.0f,
			 0.0f,  0.0f,  1.0f,     0.0f, -1.0f,  0.0f,     1.0f,  0.0f,
			
			// +Z
			 0.0f,  0.0f,  1.0f,     0.0f,  0.0f,  1.0f,     0.0f,  0.0f,
			 1.0f,  0.0f,  1.0f,     0.0f,  0.0f,  1.0f,     0.0f,  1.0f,
			 1.0f,  1.0f,  1.0f,     0.0f,  0.0f,  1.0f,     1.0f,  1.0f,
			 0.0f,  1.0f,  1.0f,     0.0f,  0.0f,  1.0f,     1.0f,  0.0f,
			 
			// -Z
			 1.0f,  0.0f,  0.0f,     0.0f,  0.0f, -1.0f,     0.0f,  0.0f,
			 0.0f,  0.0f,  0.0f,     0.0f,  0.0f, -1.0f,     0.0f,  1.0f,
			 0.0f,  1.0f,  0.0f,     0.0f,  0.0f, -1.0f,     1.0f,  1.0f,
			 1.0f,  1.0f,  0.0f,     0.0f,  0.0f, -1.0f,     1.0f,  0.0f,
		};
		*/

		f32 vertices[] = {
			 0.0f,  0.0f,  1.0f,		0.0f, 0.0f,
			 1.0f,  0.0f,  1.0f,		0.0f, 1.0f,
			 1.0f,  1.0f,  1.0f,		1.0f, 1.0f,
			 0.0f,  1.0f,  1.0f,		1.0f, 0.0f,
		};

		u32 indices[] = {
			0, 1, 2,
			2, 3, 0,
		};

		m_vao.bind();

		m_vbo.setData(vertices, sizeof(vertices));
		m_vbo.setLayout({
			AttribType::FLOAT3,
			AttribType::FLOAT2,
		});

		m_ibo.setData(indices, sizeof(indices));

		m_vao.unbind();

		// Create shader.
		m_shader.create_from_src(
			R"(
				#version 430 core

				layout (location = 0) in vec3 aPos;
				layout (location = 1) in vec2 aUV;

				uniform mat4 u_MVP;
				uniform float u_Time;

				layout (location = 0) out vec2 uv;

				void main() {
					gl_Position = u_MVP * vec4(aPos, 1.0);
					uv = aUV;
				}
			)",
			R"(
				#version 430 core

				layout (location = 0) in vec2 uv;

				layout (location = 0) out vec4 fragCol;

				void main() {
					fragCol = vec4(uv, 0.25, 1.0);
				}
			)");

		// Set up camera
		m_camera.asp = 1280.0f / 720.0f;
		m_camera.fov = PI / 3.0;
		m_camera.near_clip = 0.1f;
		m_camera.far_clip = 1000.0f;
		m_camera.delta = true;

		// Enable stuff
		glEnable(GL_DEPTH_TEST);

		// should be enabled when drawing terrain.
		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);
		glFrontFace(GL_CCW);

	}
	void GameLayer::OnDetach() {

	}
	void GameLayer::OnUpdate(f32 dt) {

		// Clear screen
		glClearColor(0.1, 0.1, 0.1, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// calucations
		vec3 forward = glm::normalize(vec3(cos(Pitch) * cos(Yaw), sin(Pitch), cos(Pitch) * sin(Yaw)));
		vec3 up = vec3(0.0f, 1.0f, 0.0f);
		vec3 right = glm::normalize(glm::cross(forward, up));

		// Input stuff
		vec2 CurrentMousePos = Input::GetMousePos();
		MouseDelta = CurrentMousePos - OldMousePos;
		OldMousePos = CurrentMousePos;					// TODO: Add this to the actual 'Input' class.

		// Input
		if (Input::IsKeyPressed(KEY_W)) CamPos += Speed * forward * dt;
		if (Input::IsKeyPressed(KEY_S)) CamPos -= Speed * forward * dt;
		if (Input::IsKeyPressed(KEY_D)) CamPos += Speed * right * dt;
		if (Input::IsKeyPressed(KEY_A)) CamPos -= Speed * right * dt;
		if (Input::IsKeyPressed(KEY_Q)) CamPos += Speed * up * dt;
		if (Input::IsKeyPressed(KEY_E)) CamPos -= Speed * up * dt;

		if (Input::IsKeyJustPressed(KEY_LEFT_SHIFT) || Input::IsKeyJustPressed(KEY_RIGHT_SHIFT)) {
			ShiftLockEnabled = !ShiftLockEnabled;		// Toggle Shift lock (kinda like in Roblox);
		}
		if (ShiftLockEnabled) {
			Yaw += MouseDelta.x * Degree * CamSensitivity;
			Pitch -= MouseDelta.y * Degree * CamSensitivity;
		}

		// calculate VP matrix

		mat4 proj = m_camera.GetProj();
		mat4 view = glm::lookAt(CamPos, CamPos + forward, up);
		mat4 model = glm::translate(mat4(1.0f), Pos);
		mat4 MVP = proj * view * model;

		m_shader.bind();
		m_shader.SetMat4("u_MVP", MVP);

		m_vao.bind();
		m_ibo.bind();
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (const void*)0);

		m_vao.unbind();

	}

} // MK