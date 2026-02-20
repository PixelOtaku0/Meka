#include <CameraController.hpp>

namespace MK {

	void CamController::init() {

		// initialize the default camera.
		m_camera.cam.asp = 1280.0f / 720.0f;
		m_camera.cam.fov = PI / 3.0;
		m_camera.cam.near_clip = 0.1f;
		m_camera.cam.far_clip = 1000.0f;
		m_camera.cam.delta = true;

		m_camera.is_primary = true;
		m_camera.is_movable = true;

		// initialize the default camera transform
		m_transform.position = { 0.0f, 0.0f, 0.0f };
		m_transform.rotation = { 0.0f, -PI / 2.0, 0.0f };
		m_transform.scale = { 1.0f, 1.0f, 1.0f };

		// assign active camera and transform
		activeCamera = &m_camera;
		activeTransform = &m_transform;
	}

	void CamController::OnUpdate(Ref<Scene> scene, f32 dt) {

		//===== Get Active Camera and Transform =====
		
		// check for an active camera in the scene
		CameraComponent* TempCam = nullptr;
		TransformComponent* TempTrans = nullptr;

		for (auto [entity, cam, trans] : scene->get().view<CameraComponent, TransformComponent>().each()) {
			if (cam.is_primary) {
				TempCam = &cam;
				TempTrans = &trans;
			}
		}

		// if scene has no camera, use the default camera.
		if (TempCam && TempTrans) {
			activeCamera = TempCam;
			activeTransform = TempTrans;
		} else {
			activeCamera = &m_camera;
			activeTransform = &m_transform;
		}


		//===== Update current camera data =====

		// update the direction vectors
		m_forward = glm::normalize(vec3(
			cos(activeTransform->rotation.x) * cos(activeTransform->rotation.y),
			sin(activeTransform->rotation.x),
			cos(activeTransform->rotation.x) * sin(activeTransform->rotation.y))
		);
		m_up = vec3(0.0f, 1.0f, 0.0f);
		m_right = glm::normalize(glm::cross(m_forward, m_up));

		// update the camera transform
		if (activeCamera->is_movable) {

			// moving + strafing
			if (Input::IsKeyPressed(KEY_W)) activeTransform->position += m_Speed * m_forward * dt;
			if (Input::IsKeyPressed(KEY_S)) activeTransform->position -= m_Speed * m_forward * dt;
			if (Input::IsKeyPressed(KEY_D)) activeTransform->position += m_Speed * m_right * dt;
			if (Input::IsKeyPressed(KEY_A)) activeTransform->position -= m_Speed * m_right * dt;
			if (Input::IsKeyPressed(KEY_Q)) activeTransform->position += m_Speed * m_up * dt;
			if (Input::IsKeyPressed(KEY_E)) activeTransform->position -= m_Speed * m_up * dt;

			// toggle shift lock
			if (Input::IsKeyJustPressed(KEY_LEFT_SHIFT) || Input::IsKeyJustPressed(KEY_RIGHT_SHIFT)) {
				m_ShiftLock = !m_ShiftLock;

				if (m_ShiftLock)
					Input::SetMouseMode(MouseMode::CAPTURED);
				else
					Input::SetMouseMode(MouseMode::NORMAL);
			}
			
			// looking around
			if (m_ShiftLock) {
				activeTransform->rotation.x = std::clamp((f32)(activeTransform->rotation.x - Input::GetMouseDelta().y * Radian * 0.5), glm::radians(-89.0f), glm::radians(89.0f));
				activeTransform->rotation.y += Input::GetMouseDelta().x * Radian * 0.5f;
			}

			if (Input::IsKeyPressed(KEY_LEFT_ALT)) {

				// Print projection matrix
				if (Input::IsKeyJustPressed(KEY_P)) {
					std::cout << "cam ctrl proj:\n";

					std::cout << "[";
					for (i32 i = 0; i < 4; i++) {
						std::cout << "[";
						for (i32 j = 0; j < 3; j++) {
							std::cout << m_proj[j][i] << ", ";
						}
						std::cout << m_proj[3][i] << "],\n";
					}
					std::cout << "]\n";
				}

				// Print view matrix
				if (Input::IsKeyJustPressed(KEY_V)) {
					std::cout << "cam ctrl view:\n";

					std::cout << "[";
					for (i32 i = 0; i < 4; i++) {
						std::cout << "[";
						for (i32 j = 0; j < 3; j++) {
							std::cout << m_view[j][i] << ", ";
						}
						std::cout << m_view[3][i] << "],\n";
					}
					std::cout << "]\n";
				}
			}
		}

		// update the view and projection matrices
		m_proj = activeCamera->cam.GetProj();
		m_view = glm::lookAt(activeTransform->position, activeTransform->position + m_forward, m_up);
	}

	vec3 CamController::getPos() const {
		if (activeTransform) {
			return activeTransform->position;
		}
		return {};
	}
	bool CamController::ShiftLock() const {
		return m_ShiftLock;
	}


	vec3 CamController::getForward() const {
		return m_forward;
	}
	vec3 CamController::getRight() const {
		return m_right;
	}
	vec3 CamController::getUp() const {
		return m_up;
	}


	mat4 CamController::getProj() const {
		return m_proj;
	}
	mat4 CamController::getView() const {
		return m_view;
	}

} // MK