#include <EditorCamera.hpp>
#include <systems/input.hpp>

namespace mk {

	EditorCamController::EditorCamController() {

		// initialize the editor camera with default settings
		m_camera.asp			= 1.0f;
		m_camera.fov			= glm::radians(60.0f);
		m_camera.near_clip		= 0.1f;
		m_camera.far_clip		= 1000.0f;
		m_camera.delta			= true;
		m_camera.is_primary 	= true;
		m_camera.is_movable 	= true;
		m_camera.is_rotatable	= true;

		m_transform.position	= vec3(-8.0f, 0.0f, 0.0f);
		m_transform.orientation = quat(1.0f, 0.0f, 0.0f, 0.0f);
		m_transform.scale		= vec3(1.0f, 1.0f, 1.0f);

		// set default active camera and transfom
		activeCamera			= &m_camera;
		activeTransform			= &m_transform;
	}

	void EditorCamController::update(Ref<Scene> scene, f32 dt) {

		// fetch active camera and transform from scene
		CameraComponent* TempCam = nullptr;
		TransformComponent* TempTrans = nullptr;

		for (auto [entity, cam, trans] : scene->get().view<CameraComponent, TransformComponent>().each()) {
			if (cam.is_primary) {
				TempCam = &cam;
				TempTrans = &trans;
				break;
			}
		}

		if (TempCam && TempTrans) {
			activeCamera = TempCam;
			activeTransform = TempTrans;
		} else {
			activeCamera = &m_camera;
			activeTransform = &m_transform;
		}

		// handle inputs & mode selection
		ivec2 mouseDelta = Input::GetMouseDelta();
		vec2 scrollDelta = Input::GetMouseScroll();

		bool isRMB = Input::IsMousePressed(MOUSE_BUTTON_RIGHT);
		bool isMMB = Input::IsMousePressed(MOUSE_BUTTON_MIDDLE);
		bool isShift = Input::IsKeyPressed(KEY_LEFT_SHIFT) || Input::IsKeyPressed(KEY_RIGHT_SHIFT);
		bool isAlt = Input::IsKeyPressed(KEY_LEFT_ALT) || Input::IsKeyPressed(KEY_RIGHT_ALT);

		// Determine operation mode dynamically based on mouse/trackpad modifiers
		if (m_camMode == CamMode::FLY || (isRMB && !isShift && !isAlt)) {
			
			m_ShiftLock = isRMB;
			Input::SetMouseMode(m_ShiftLock ? MouseMode::CAPTURED : MouseMode::NORMAL);
			fly(dt);
		} 
		else if (isMMB || (isRMB && isShift)) {
			
			m_ShiftLock = true;
			Input::SetMouseMode(MouseMode::CAPTURED);
			pan(dt);
		} 
		else if (isAlt || isRMB) {
			
			m_ShiftLock = true;
			Input::SetMouseMode(MouseMode::CAPTURED);
			orbit(dt);
		} 
		else {
			m_ShiftLock = false;
			Input::SetMouseMode(MouseMode::NORMAL);
		}

		// handle zoom
		if (activeCamera->is_movable && scrollDelta.y != 0.0f) {
			float zoomFactor = scrollDelta.y * 0.1f * m_distance;
			m_distance = std::max(0.1f, m_distance - zoomFactor);
			
			// Adjust position relative to pivot
			if (m_camMode != CamMode::FLY) {
				activeTransform->position = m_pivotPos - m_forward * m_distance;
			}
		}

		// update basis vectors & matrices
		updateDirVectors();

		m_proj = activeCamera->GetProj();
		m_view = glm::lookAt(activeTransform->position, activeTransform->position + m_forward, m_up);
	}

	void EditorCamController::updateAspect(Ref<Scene> scn, vec2 oldSize, vec2 newSize) {

		f32 asp = newSize.x / newSize.y;	// the new aspect ratio
		f32 dh = newSize.y / oldSize.y;		// ratio between old and new height

		// update editor camera
		m_camera.asp = asp;
		m_camera.zoom *= dh;
		m_camera.delta = true;

		// update scene cameras
		for (auto [entity, cam] : scn->get().view<CameraComponent>().each()) {
			cam.asp = asp;
			cam.zoom *= dh;
			cam.delta = true;
		}
	}

	vec3 EditorCamController::getPos() const { return activeTransform ? activeTransform->position : vec3(0.0f); }
	bool EditorCamController::ShiftLock() const { return m_ShiftLock; }
	vec3 EditorCamController::getForward() const { return m_forward; }
	vec3 EditorCamController::getRight() const { return m_right; }
	vec3 EditorCamController::getUp() const { return m_up; }
	mat4 EditorCamController::getProj() const { return m_proj; }
	mat4 EditorCamController::getView() const { return m_view; }
	EditorCamController::CamMode EditorCamController::getCamMode() { return m_camMode; }
	void EditorCamController::setCamMode(CamMode mode) { m_camMode = mode; }
	void EditorCamController::setPivot(vec3 pos) { m_pivotPos = pos; }

	void EditorCamController::updateDirVectors() {
		
		// Calculate forward vector from spherical angles (m_pivotRot.x = pitch, m_pivotRot.y = yaw)
		vec3 dir;
		dir.x = cos(m_pivotRot.y) * cos(m_pivotRot.x);
		dir.y = sin(m_pivotRot.x);
		dir.z = sin(m_pivotRot.y) * cos(m_pivotRot.x);

		m_forward = glm::normalize(dir);
		m_right   = glm::normalize(glm::cross(m_forward, vec3(0.0f, 1.0f, 0.0f)));
		m_up      = glm::normalize(glm::cross(m_right, m_forward));

		// Keep activeTransform orientation synced for external queries
		activeTransform->orientation = glm::quatLookAt(m_forward, m_up);
	}

	void EditorCamController::orbit(f32 dt) {
		if (!activeCamera->is_rotatable) return;

		ivec2 mdelta = Input::GetMouseDelta();
		float sensitivity = 0.005f;

		// Update pitch and yaw
		m_pivotRot.y += mdelta.x * sensitivity;
		m_pivotRot.x -= mdelta.y * sensitivity;
		m_pivotRot.x = std::clamp(m_pivotRot.x, glm::radians(-89.0f), glm::radians(89.0f));

		updateDirVectors();

		// Position camera relative to orbit pivot
		activeTransform->position = m_pivotPos - m_forward * m_distance;
	}

	void EditorCamController::pan(f32 dt) {
		if (!activeCamera->is_movable) return;

		ivec2 mdelta = Input::GetMouseDelta();
		float panSpeed = 0.002f * m_distance;	// pan speed scales with distance
		vec3 deltaPos = (-m_right * (float)mdelta.x + m_up * (float)mdelta.y) * panSpeed;
		
		// shift both pivot and camera position in lockstep
		m_pivotPos += deltaPos;
		activeTransform->position += deltaPos;
	}

	void EditorCamController::fly(f32 dt) {
		ivec2 mdelta = Input::GetMouseDelta();
		float sensitivity = 0.003f;

		// rotation (FPS style)
		if (activeCamera->is_rotatable && (mdelta.x != 0 || mdelta.y != 0)) {
			m_pivotRot.y += mdelta.x * sensitivity;
			m_pivotRot.x -= mdelta.y * sensitivity;
			m_pivotRot.x = std::clamp(m_pivotRot.x, glm::radians(-89.0f), glm::radians(89.0f));
			
			updateDirVectors();
		}

		// movement (WASDQE)
		if (activeCamera->is_movable) {
			float speed = m_speed;
			if (Input::IsKeyPressed(KEY_LEFT_SHIFT)) speed *= 2.5f; // Fast fly modifier TODO: revise this

			vec3 moveDir(0.0f);
			if (Input::IsKeyPressed(KEY_W)) moveDir += m_forward;
			if (Input::IsKeyPressed(KEY_S)) moveDir -= m_forward;
			if (Input::IsKeyPressed(KEY_D)) moveDir += m_right;
			if (Input::IsKeyPressed(KEY_A)) moveDir -= m_right;
			if (Input::IsKeyPressed(KEY_E)) moveDir += vec3(0.0f, 1.0f, 0.0f);
			if (Input::IsKeyPressed(KEY_Q)) moveDir -= vec3(0.0f, 1.0f, 0.0f);

			if (glm::length(moveDir) > 0.0f) {
				moveDir = glm::normalize(moveDir);
				activeTransform->position += moveDir * speed * dt;
				
				// Keep pivot ahead of camera so switching back to Orbit feels seamless
				m_pivotPos = activeTransform->position + m_forward * m_distance;
			}
		}
	}

} // mk