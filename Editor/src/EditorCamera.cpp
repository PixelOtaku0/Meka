#include <EditorCamera.hpp>

namespace mk {

	EditorCamController::EditorCamController() {

		// initialize the default camera.
		m_camera.asp = 1.0f;
		m_camera.fov = glm::degrees(60.0f);
		m_camera.near_clip = 0.1f;
		m_camera.far_clip = 1000.0f;
		m_camera.delta = true;

		// initialize settings
		m_camera.is_primary = true;
		m_camera.is_movable = true;
		m_camera.is_rotatable = true;

		// initialize the default camera transform
		m_transform.position = vec3(0.0f, 0.0f, 0.0f);
		m_transform.orientation = quat(1.0f, 0.0f, 0.0f, 0.0f);	// quat(-glm::sqrt(2.0f) / 2.0f, 0.0f, glm::sqrt(2.0f) / 2.0f, 0.0f);	// makes it face the negative Z direction
		m_transform.scale = vec3(1.0f, 1.0f, 1.0f);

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

		// if the scene has an active camera and an active camera transform use those instead of the defaults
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
		updateDirVectors();

		// update vantage point
		if (m_camMode == CamMode::FLY) {

			// toggle shift lock
			if (Input::IsKeyJustPressed(KEY_LEFT_SHIFT) || Input::IsKeyJustPressed(KEY_RIGHT_SHIFT)) m_ShiftLock = !m_ShiftLock;
			Input::SetMouseMode(m_ShiftLock ? MouseMode::CAPTURED : MouseMode::NORMAL);
			fly(dt);
		}
		else {

			// if 'shft' orbit
			m_ShiftLock = Input::IsKeyPressed(KEY_LEFT_SHIFT) || Input::IsKeyPressed(KEY_RIGHT_SHIFT);
			Input::SetMouseMode(m_ShiftLock ? MouseMode::CAPTURED : MouseMode::NORMAL);
			orbit(dt);
		}

		// update the view and projection matrices
		m_proj = activeCamera->GetProj();
		m_view = glm::lookAt(activeTransform->position, activeTransform->position + m_forward, m_up);
	}
	void EditorCamController::updateAspect(Ref<Scene> scene, f32 asp) {
		m_camera.asp = asp;
		m_camera.delta = true;

		for (auto [entity, cam] : scene->get().view<CameraComponent>().each()) {
			cam.asp = asp;
			cam.delta = true;
		}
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

	EditorCamController::CamMode EditorCamController::getCamMode() {
		return m_camMode;
	}
	void EditorCamController::setCamMode(CamMode mode) {
		m_camMode = mode;
	}

	void EditorCamController::setPivot(vec3 pos) {
		m_pivotPos = pos;
	}

	void EditorCamController::updateDirVectors() {
		// vec3 rotation = glm::eulerAngles(activeTransform->orientation);
		// m_forward = glm::normalize(vec3(cos(rotation.x) * cos(rotation.y), sin(rotation.x), cos(rotation.x) * sin(rotation.y)));

		m_forward = glm::normalize(activeTransform->orientation * vec3(0.0f, 0.0f, -1.0f));
		m_up = vec3(0.0f, 1.0f, 0.0f);
		m_right = glm::normalize(glm::cross(m_forward, m_up));
	}

	void EditorCamController::orbit(f32 dt) {

		// rotate around pivot
		if (activeCamera->is_rotatable && m_ShiftLock) {
			ivec2 mdelta = Input::GetMouseDelta();
			m_pivotRot.y += mdelta.x * 0.01f;
			m_pivotRot.x = std::clamp(m_pivotRot.x - mdelta.y * 0.01f, glm::radians(-89.0f), glm::radians(89.0f));
		}

		// build forward from pivot rotation (NOT transform rotation)
		m_forward.x = cos(m_pivotRot.x) * cos(m_pivotRot.y);
		m_forward.y = sin(m_pivotRot.x);
		m_forward.z = cos(m_pivotRot.x) * sin(m_pivotRot.y);
		m_forward = glm::normalize(m_forward);
		m_right = glm::normalize(glm::cross(m_forward, vec3(0, 1, 0)));
		m_up = glm::normalize(glm::cross(m_right, m_forward));

		// zoom (distance to pivot)
		if (activeCamera->is_movable && m_ShiftLock) {
			m_distance = std::max(m_distance - Input::GetMouseScroll().y * glm::sqrt(m_distance), 1.0f);
		}

		// final camera position
		activeTransform->position = m_pivotPos - m_forward * m_distance;
	}
	void EditorCamController::pan(f32 dt) {

		if (activeCamera->is_movable) {
			ivec2 mdelta = Input::GetMouseDelta();
			float panSpeed = 0.005f * m_distance;

			vec3 move = -m_right * (float)mdelta.x * panSpeed + m_up * (float)mdelta.y * panSpeed;
			m_pivotPos += move;
			activeTransform->position += move;
		}
	}
	void EditorCamController::fly(f32 dt) {

		// update camera position
		if (activeCamera->is_movable && m_ShiftLock) {
			if (Input::IsKeyPressed(KEY_W)) activeTransform->position += m_speed * m_forward * dt;
			if (Input::IsKeyPressed(KEY_S)) activeTransform->position -= m_speed * m_forward * dt;
			if (Input::IsKeyPressed(KEY_D)) activeTransform->position += m_speed * m_right * dt;
			if (Input::IsKeyPressed(KEY_A)) activeTransform->position -= m_speed * m_right * dt;
			if (Input::IsKeyPressed(KEY_Q)) activeTransform->position += m_speed * m_up * dt;
			if (Input::IsKeyPressed(KEY_E)) activeTransform->position -= m_speed * m_up * dt;
		}

		// update camera rotation
		if (activeCamera->is_rotatable && m_ShiftLock) {
			ivec2 mouseDelta = Input::GetMouseDelta();
			glm::quat yaw = glm::quat(glm::angleAxis(-mouseDelta.x * 0.01f, vec3(0, 1, 0)));
			glm::quat pitch = glm::quat(glm::angleAxis(-mouseDelta.y * 0.01f, vec3(1, 0, 0)));
			activeTransform->orientation = glm::normalize(yaw * activeTransform->orientation * pitch);
		}
	}

} // mk