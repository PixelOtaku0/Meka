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

		m_chunks.emplace_back(vec3(0.0f, 0.0f, 0.0f));
		m_chunks.emplace_back(vec3(1.0f, 0.0f, 0.0f));

		// Create shader.
		m_shader.create_from_src(
			R"(
				#version 430 core

				layout (location = 0) in vec3 aPos;
				layout (location = 1) in vec3 aNorm;
				layout (location = 2) in vec2 aUV;

				layout (location = 0) out vec3 normal;
				layout (location = 1) out vec2 uv;

				uniform	mat4 u_VP;
				uniform	mat4 u_M;

				void main() {
					gl_Position = u_VP * u_M * vec4(aPos, 1.0);
					normal = aNorm;
					uv = aUV;
				}
			)",
			R"(
				#version 430 core
				
				layout (location = 0) in vec3 normal;
				layout (location = 1) in vec2 uv;

				layout (location = 0) out vec4 fragCol;

				uniform vec3 u_ViewPos;

				void main() {
					vec3 objCol = vec3(0.1, 0.6, 0.4);
					vec3 N = normalize(normal);

					vec3 lightDir = vec3(-0.3, -1.0, -0.5);
					vec3 lightCol = vec3(0.8, 0.9, 0.7);

					float ambientStrength = 0.15;
					vec3 ambient = ambientStrength * objCol;

					float diff = max(dot(N, -lightDir), 0.0);
					vec3 diffuse = diff * objCol;

					vec3 viewDir = normalize(u_ViewPos);
					vec3 reflectDir = reflect(lightDir, N);

					float specStrength = 0.4;
					float shininess = 32.0;
					float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
					vec3 specular = specStrength * spec * lightCol;

					vec3 outCol = (ambient + diffuse + specular) * objCol;
					fragCol = vec4(outCol, 1.0);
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

		// glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	}
	void GameLayer::OnDetach() {
		for (auto& block : m_chunks) {
			block.del();
		}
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

		// Input										// TODO: Make the camera controller and integrate it with the scene system.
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
		if (Input::IsKeyPressed(KEY_F)) {
			std::cout << "forward = [" << forward.x << "," << forward.y << "," << forward.z << "]" << std::endl;
		}
		if (Input::IsKeyPressed(KEY_J)) {

			m_chunks[0].add(
				ivec3(
					(i32)CamPos.x,
					(i32)CamPos.y,
					(i32)CamPos.z
				),
				BlockType::DIRT);
		}
		if (Input::IsKeyPressed(KEY_P)) {
			f64 fps = (dt != 0.0f) ? 1.0 / dt : 60.0;
			std::cout << "fps = " << fps << std::endl;
		}

		// calculate VP matrix

		mat4 proj = m_camera.GetProj();
		mat4 view = glm::lookAt(CamPos, CamPos + forward, up);
		mat4 VP = proj * view;

		m_shader.bind();
		m_shader.SetMat4("u_VP", VP);

		// go through every chunk mesh.
		for (auto& chunk : m_chunks) {

			// draw the chunk mesh.
			chunk.draw(CamPos, VP, m_shader);

			// reconstruct if dirty.
			if (chunk.dirty()) chunk.reconstruct();
		}
	}

} // MK