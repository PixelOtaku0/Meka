#include <EditorCamera.hpp>

namespace MK {

	void EditorCamController::init(u32 width, u32 height) {

		// initialize the default camera.
		m_camera.cam.asp = width / height;
		m_camera.cam.fov = PI/3;
		m_camera.cam.near_clip = 0.1f;
		m_camera.cam.far_clip = 1000.0f;
		m_camera.cam.delta = true;

		// initialize settings
		m_camera.is_primary = true;
		m_camera.is_movable = true;
		m_camera.is_rotatable = true;

		// initialize the default camera transform
		m_transform.position = { 0.0f, 0.0f, 0.0f };
		m_transform.rotation = { 0.0f, -PI/2, 0.0f };
		m_transform.scale = { 1.0f, 1.0f, 1.0f };

		// assign active camera and transform
		activeCamera = &m_camera;
		activeTransform = &m_transform;
	}

	void EditorCamController::update(Ref<Scene> scene, f32 dt) {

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
		}
		else {
			activeCamera = &m_camera;
			activeTransform = &m_transform;
		}


		//===== Update current camera data =====

		// update direction vectors

		// toggle shift lock
		if (Input::IsKeyJustPressed(KEY_LEFT_SHIFT) || Input::IsKeyJustPressed(KEY_RIGHT_SHIFT)) {
			m_ShiftLock = !m_ShiftLock;
			Input::SetMouseMode((m_ShiftLock) ? MouseMode::CAPTURED : MouseMode::NORMAL);
		}

		// update vantage point
		switch (m_camMode) {
		case CamMode::ORBIT: orbit(dt); break;
		case CamMode::PAN: pan(dt); break;
		case CamMode::FLY: fly(dt); break;
		}

		// update the view and projection matrices
		m_proj = activeCamera->cam.GetProj();
		m_view = glm::lookAt(activeTransform->position, activeTransform->position + m_forward, m_up);
	}

	vec3 EditorCamController::getPos() const {
		if (activeTransform) {
			return activeTransform->position;
		}
		return {};
	}
	bool EditorCamController::ShiftLock() const {
		return m_ShiftLock;
	}

	vec3 EditorCamController::getForward() const {
		return m_forward;
	}
	vec3 EditorCamController::getRight() const {
		return m_right;
	}
	vec3 EditorCamController::getUp() const {
		return m_up;
	}

	mat4 EditorCamController::getProj() const {
		return m_proj;
	}
	mat4 EditorCamController::getView() const {
		return m_view;
	}

	void EditorCamController::updateDirVectors() {
		m_forward = glm::normalize(vec3(
			cos(activeTransform->rotation.x) * cos(activeTransform->rotation.y),
			sin(activeTransform->rotation.x),
			cos(activeTransform->rotation.x) * sin(activeTransform->rotation.y))
		);
		m_up = vec3(0.0f, 1.0f, 0.0f);
		m_right = glm::normalize(glm::cross(m_forward, m_up));
	}

	void EditorCamController::orbit(f32 dt) {

	}
	void EditorCamController::pan(f32 dt) {

		// orbit
		if (activeCamera->is_rotatable && m_ShiftLock) {
			ivec2 mdelta = Input::GetMouseDelta();

			m_pivotRot.y += mdelta.x;
			m_pivotRot.x = std::clamp(m_pivotRot.x - mdelta.y, glm::radians(-89.0f), glm::radians(89.0f));
		}

		// zoom
		float scroll = Input::GetMouseScroll().y;
		m_distance -= scroll * 2.0f;
		m_distance = std::max(m_distance, 0.5f);

		updateDirVectors();

		// Compute position from pivot
		activeTransform->position = m_pivotPos - m_forward * m_distance;
	}
	void EditorCamController::fly(f32 dt) {

		// update camera position
		if (activeCamera->is_movable) {

			vec3 previousPos = activeTransform->position;

			if (Input::IsKeyPressed(KEY_W)) activeTransform->position += m_Speed * m_forward * dt;
			if (Input::IsKeyPressed(KEY_S)) activeTransform->position -= m_Speed * m_forward * dt;
			if (Input::IsKeyPressed(KEY_D)) activeTransform->position += m_Speed * m_right * dt;
			if (Input::IsKeyPressed(KEY_A)) activeTransform->position -= m_Speed * m_right * dt;
			if (Input::IsKeyPressed(KEY_Q)) activeTransform->position += m_Speed * m_up * dt;
			if (Input::IsKeyPressed(KEY_E)) activeTransform->position -= m_Speed * m_up * dt;

			if (activeTransform->position != previousPos) activeCamera->cam.delta = true;
		}

		// update camera rotation
		if (activeCamera->is_rotatable && m_ShiftLock) {

			vec3 previousRotation = activeTransform->rotation;

			activeTransform->rotation.x = std::clamp((f32)(activeTransform->rotation.x - Input::GetMouseDelta().y * Radian * 0.5), glm::radians(-89.0f), glm::radians(89.0f));
			activeTransform->rotation.y += Input::GetMouseDelta().x * Radian * 0.5f;

			if (activeTransform->rotation != previousRotation) activeCamera->cam.delta = true;
		}
	}

} // MK