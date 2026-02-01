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

static MK::BlockType selectedBlock = MK::BlockType::DIRT;


namespace MK {

	void GameLayer::OnAttach() {

		terrain.init();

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
		for (auto& [chunk_pos, chunk] : m_chunks) {
			chunk.del();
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
			std::cout << "selected block type: " << (i32)selectedBlock << std::endl;
			terrain.add(CamPos.x, CamPos.y, CamPos.z, selectedBlock);
		}
		if (Input::IsKeyPressed(KEY_P)) {
			f64 fps = (dt != 0.0f) ? 1.0 / dt : 60.0;
			std::cout << "fps = " << fps << std::endl;
		}
		if (Input::IsKeyPressed(KEY_1)) {
			selectedBlock = BlockType::DIRT;
			std::cout << "Dirt";
		}
		if (Input::IsKeyPressed(KEY_2)) {
			selectedBlock = BlockType::GRASS;
			std::cout << "Grass";
		}

		// calculate VP matrix

		mat4 proj = m_camera.GetProj();
		mat4 view = glm::lookAt(CamPos, CamPos + forward, up);
		mat4 VP = proj * view;

		terrain.draw(CamPos, VP);
	}

} // MK