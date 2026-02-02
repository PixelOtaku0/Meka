#include <Game/CameraController.hpp>
#include <input.hpp>

namespace MK {

	void CamController::init() {

		// initialize the default camera.
		m_camera = {};
		m_camera.cam.asp = 1280.0f / 720.0f;				// change to the current window size once resizing is enabled.
		m_camera.cam.fov = PI / 3.0;						// 60 degrees by default
		m_camera.cam.near_clip = 0.1f;
		m_camera.cam.far_clip = 1000.0f;
		m_camera.cam.delta = true;

		m_camera.is_primary = true;
		m_camera.is_movable = true;

		// initialize the default camera transform
		m_transform = {};
		m_transform.position = { 0.0f, 0.0f, 0.0f };
		m_transform.rotation = { 0.0f, -PI / 2, 0.0f };
		m_transform.scale = { 1.0f, 1.0f, 1.0f };

		// assign active camera and transform
		activeCamera = &m_camera;
		activeTransform = &m_transform;
	}

	void CamController::OnUpdate(Ref<Scene> scene, f32 dt) {

		//===== Get Active Camera and Transform =====

		// clear active camera and transform
		activeCamera = nullptr;
		activeTransform = nullptr;

		// check for an active camera in the scene
		for (auto [entity, cam, trans] : scene->get().view<CameraComponent, TransformComponent>().each()) {
			if (cam.is_primary) {
				activeCamera = &cam;
				activeTransform = &trans;
			}
		}

		// if scene has no camera, use the default camera.
		activeCamera = &m_camera;
		activeTransform = &m_transform;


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
			if (Input::IsKeyPressed(KEY_W)) activeTransform->position += m_Speed * m_forward * dt;
			if (Input::IsKeyPressed(KEY_S)) activeTransform->position -= m_Speed * m_forward * dt;
			if (Input::IsKeyPressed(KEY_D)) activeTransform->position += m_Speed * m_right * dt;
			if (Input::IsKeyPressed(KEY_A)) activeTransform->position -= m_Speed * m_right * dt;
			if (Input::IsKeyPressed(KEY_Q)) activeTransform->position += m_Speed * m_up * dt;
			if (Input::IsKeyPressed(KEY_E)) activeTransform->position -= m_Speed * m_up * dt;
		}

		// update the view and projection matrices
		mat4 proj = activeCamera->cam.GetProj();
		mat4 view = glm::lookAt(activeTransform->position, activeTransform->position + m_forward, m_up);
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