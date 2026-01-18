#include <Game/Game.hpp>
#include <iostream>

#include <input.hpp>
#include <scene.hpp>
#include <glad/glad.h>

#include <Game/Components.hpp>
#include <Game/Chunk.hpp>

// TODO: add a bunch of this to their own classes before this becomes spagetti. But as of right now it works just fine.

static constexpr f64 PI = 3.1415926536;
static constexpr f64 Radian = (2.0f * PI) / 360;		// 1 degree in radians (0.01745329252)
static constexpr f64 CamSensitivity = 0.5;				// Worked surprisingly well, I'm not changing it for now.

static f32 Angl = 0.0;

static f32 Speed = 5.0f;

static f64 Yaw = -PI / 2.0;
static f64 Pitch = 0.0;
static vec3 CamPos = { 0.0f, 0.0f, 0.0f };

static vec3 Pos = { 0.0f, 0.0f, 0.0f };

static bool ShiftLockEnabled = false;



namespace MK {

	void GameLayer::OnAttach() {

		Vertex vertices[]{

			// +X
			{{ 1.0f,  0.0f,  0.0f}, {0.0f,  0.0f}},
			{{ 1.0f,  1.0f,  0.0f}, {0.0f,  1.0f}},
			{{ 1.0f,  1.0f,  1.0f}, {1.0f,  1.0f}},
			{{ 1.0f,  0.0f,  1.0f}, {1.0f,  0.0f}},

			// -X
			{{ 0.0f,  0.0f,  1.0f}, {0.0f,  0.0f}},
			{{ 0.0f,  1.0f,  1.0f}, {0.0f,  1.0f}},
			{{ 0.0f,  1.0f,  0.0f}, {1.0f,  1.0f}},
			{{ 0.0f,  0.0f,  0.0f}, {1.0f,  0.0f}},

			// +Y
			{{ 0.0f,  1.0f,  0.0f}, {0.0f,  0.0f}},
			{{ 1.0f,  1.0f,  0.0f}, {0.0f,  1.0f}},
			{{ 1.0f,  1.0f,  1.0f}, {1.0f,  1.0f}},
			{{ 0.0f,  1.0f,  1.0f}, {1.0f,  0.0f}},

			// -Y
			{{ 0.0f,  0.0f,  1.0f}, {0.0f,  0.0f}},
			{{ 1.0f,  0.0f,  1.0f}, {0.0f,  1.0f}},
			{{ 1.0f,  0.0f,  0.0f}, {1.0f,  1.0f}},
			{{ 0.0f,  0.0f,  0.0f}, {1.0f,  0.0f}},

			// +Z
			{{ 0.0f,  0.0f,  1.0f}, {0.0f,  0.0f}},
			{{ 1.0f,  0.0f,  1.0f}, {0.0f,  1.0f}},
			{{ 1.0f,  1.0f,  1.0f}, {1.0f,  1.0f}},
			{{ 0.0f,  1.0f,  1.0f}, {1.0f,  0.0f}},

			// -Z
			{{ 1.0f,  0.0f,  0.0f}, {0.0f,  0.0f}},
			{{ 0.0f,  0.0f,  0.0f}, {0.0f,  1.0f}},
			{{ 0.0f,  1.0f,  0.0f}, {1.0f,  1.0f}},
			{{ 1.0f,  1.0f,  0.0f}, {1.0f,  0.0f}},
		};

		u32 indices[] = {			// [0, 1, 2, 2, 3, 0][ index % 6 ] + quad_index. Thats the formula basically :D
			0,  1,  2,
			2,  3,  0,

			4,  5,  6,
			6,  7,  4,

			8,  9,  10,
			10, 11, 8,

			12, 13, 14,
			14, 15, 12,

			16, 17, 18,
			18, 19, 16,

			20, 21, 22,
			22, 23, 20,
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

				uniform	mat4 u_VP;	
				uniform mat4 u_M;

				layout (location = 0) out vec2 uv;

				void main() {
					gl_Position = u_VP * u_M * vec4(aPos, 1.0);
					uv = aUV;
				}
			)",
			R"(
				#version 430 core

				layout (location = 0) in vec2 uv;

				uniform vec3 u_Col;

				layout (location = 0) out vec4 fragCol;

				void main() {
					fragCol = vec4(u_Col, 1.0);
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
		// glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);
		glFrontFace(GL_CCW);

		// glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	}
	void GameLayer::OnDetach() {

	}
	void GameLayer::OnUpdate(f32 dt) {

		Angl += Radian;
		if (Angl >= 2 * PI) Angl = 0.0f;

		// Clear screen
		glClearColor(0.1, 0.1, 0.1, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// calucations
		vec3 forward = glm::normalize(vec3(cos(Pitch) * cos(Yaw), sin(Pitch), cos(Pitch) * sin(Yaw)));
		vec3 up = vec3(0.0f, 1.0f, 0.0f);										// I won't be doing roll yet. Maybe in the future, not right now.
		vec3 right = glm::normalize(glm::cross(forward, up));

		// Input										// TODO: Make a simple camera controller.
		if (Input::IsKeyPressed(KEY_W)) CamPos += Speed * forward * dt;
		if (Input::IsKeyPressed(KEY_S)) CamPos -= Speed * forward * dt;
		if (Input::IsKeyPressed(KEY_D)) CamPos += Speed * right * dt;
		if (Input::IsKeyPressed(KEY_A)) CamPos -= Speed * right * dt;
		if (Input::IsKeyPressed(KEY_Q)) CamPos += Speed * up * dt;
		if (Input::IsKeyPressed(KEY_E)) CamPos -= Speed * up * dt;

		if (Input::IsKeyJustPressed(KEY_LEFT_SHIFT) || Input::IsKeyJustPressed(KEY_RIGHT_SHIFT)) {
			ShiftLockEnabled = !ShiftLockEnabled;		// Toggle Shift lock (kinda like in Roblox);

			if (ShiftLockEnabled)
				Input::SetMouseMode(MouseMode::CAPTURED);
			else
				Input::SetMouseMode(MouseMode::NORMAL);
		}
		if (ShiftLockEnabled) {
			Yaw += Input::GetMouseDelta().x * Radian * CamSensitivity;
			Pitch = std::clamp((f32)(Pitch - Input::GetMouseDelta().y * Radian * CamSensitivity), glm::radians(-89.0f), glm::radians(89.0f));


		}

		// calculate VP matrix

		mat4 proj = m_camera.GetProj();
		mat4 view = glm::lookAt(CamPos, CamPos + forward, up);
		mat4 VP = proj * view;

		m_shader.bind();
		m_shader.SetMat4("u_VP", VP);

		for (f32 z = 0.0f; z < 6; z += 1.0f) {
			for (f32 y = 0.0f; y < 6; y += 1.0f) {
				for (f32 x = 0.0f; x < 6; x += 1.0f) {

					mat4 model = glm::translate(mat4(1.0f), {x, y, z});
					m_shader.SetMat4("u_M", model);
					m_shader.SetVec3("u_Col", vec3( x, y, z ) / 6.0f);

					m_vao.bind();
					m_ibo.bind();
					glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, (const void*)0);

					m_vao.unbind();
				}
			}
		}
	}
} // MK