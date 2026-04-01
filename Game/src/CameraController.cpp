#include <CameraController.hpp>

namespace MK {

	void CamController::init() {

		// initialize the default camera.
		m_camera.cam.asp = 1280.0f / 720.0f;
		m_camera.cam.fov = PI / 3.0;
		m_camera.cam.near_clip = 0.1f;
		m_camera.cam.far_clip = 1000.0f;
		m_camera.cam.local_pos = { 0.0f, 0.0f, 0.0f };
		m_camera.cam.local_rotation = { 0.0f, -PI / 2.0, 0.0f };
		m_camera.cam.delta = true;


		// initialize settings
		m_camera.is_primary = true;
		m_camera.is_movable = true;
		m_camera.is_rotatable = true;


		// initialize the default camera transform
		m_transform.position = { 0.0f, 0.0f, 0.0f };
		m_transform.rotation = { 0.0f, 0.0f, 0.0f };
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
			cos(activeCamera->cam.local_rotation.x) * cos(activeCamera->cam.local_rotation.y),
			sin(activeCamera->cam.local_rotation.x),
			cos(activeCamera->cam.local_rotation.x) * sin(activeCamera->cam.local_rotation.y))
		);
		m_up = vec3(0.0f, 1.0f, 0.0f);
		m_right = glm::normalize(glm::cross(m_forward, m_up));


		// Update camera position
		if (activeCamera->is_movable) {

			// Move + Strafe
			if (Input::IsKeyPressed(KEY_W)) activeCamera->cam.local_pos += m_Speed * m_forward * dt;
			if (Input::IsKeyPressed(KEY_S)) activeCamera->cam.local_pos -= m_Speed * m_forward * dt;
			if (Input::IsKeyPressed(KEY_D)) activeCamera->cam.local_pos += m_Speed * m_right * dt;
			if (Input::IsKeyPressed(KEY_A)) activeCamera->cam.local_pos -= m_Speed * m_right * dt;
			if (Input::IsKeyPressed(KEY_Q)) activeCamera->cam.local_pos += m_Speed * m_up * dt;
			if (Input::IsKeyPressed(KEY_E)) activeCamera->cam.local_pos -= m_Speed * m_up * dt;

		}

		// Update camera rotation
		if (activeCamera->is_rotatable) {

			// toggle shift lock
			if (Input::IsKeyJustPressed(KEY_LEFT_SHIFT) || Input::IsKeyJustPressed(KEY_RIGHT_SHIFT)) {
				m_ShiftLock = !m_ShiftLock;

				// set mouse mode
				if (m_ShiftLock)	Input::SetMouseMode(MouseMode::CAPTURED);
				else				Input::SetMouseMode(MouseMode::NORMAL);
			}

			// Rotate camera
			if (m_ShiftLock) {
				activeCamera->cam.local_rotation.x = std::clamp((f32)(activeCamera->cam.local_rotation.x - Input::GetMouseDelta().y * Radian * 0.5), glm::radians(-89.0f), glm::radians(89.0f));
				activeCamera->cam.local_rotation.y += Input::GetMouseDelta().x * Radian * 0.5f;
			}
		}

		// update the view and projection matrices
		m_proj = activeCamera->cam.GetProj();
		m_view = glm::lookAt(activeTransform->position + activeCamera->cam.local_pos, activeTransform->position + activeCamera->cam.local_pos + m_forward, m_up);
	}

	vec3 CamController::getPos() const {
		if (activeTransform) {
			return activeTransform->position + activeCamera->cam.local_pos;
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