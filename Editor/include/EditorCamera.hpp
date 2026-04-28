#pragma once

#include <Meka/Meka.hpp>
#include <Components.hpp>

namespace MK {

	class EditorCamController {
	public:

		enum class CamMode {
			ORBIT,
			PAN,
			FLY
		};

		EditorCamController() = default;
		void init(u32 width, u32 height);

		CameraComponent* activeCamera = nullptr;			// The current active camera.
		TransformComponent* activeTransform = nullptr;		// The current active camera transform.

		void update(Ref<Scene>, f32 dt);					// Update the camera controller.
		
		bool ShiftLock() const;

		vec3 getPos() const;

		vec3 getForward() const;
		vec3 getRight() const;
		vec3 getUp() const;

		mat4 getProj() const;
		mat4 getView() const;

	private:
		void updateDirVectors();

		void orbit(f32 dt);
		void pan(f32 dt);
		void fly(f32 dt);

	private:
		CameraComponent m_camera;
		TransformComponent m_transform;

		vec3 m_forward = { 0.0f,  0.0f, -1.0f };			// The forward direction of the camera
		vec3 m_right = { 1.0f,  0.0f,  0.0f };				// The right direction of the camera
		vec3 m_up = { 0.0f,  1.0f,  0.0f };					// The up vector of the camera (just gonna be the world up vector, roll might not be implemented).

		mat4 m_proj = mat4(1.0f);							// projection matrix
		mat4 m_view = mat4(1.0f);							// view matrix

		bool m_ShiftLock = false;							// capture mouse

		CamMode m_camMode = CamMode::ORBIT;					// determines how u change your vantage point.

		vec3 m_pivotPos = { 0.0f, 0.0f, 0.0f };				// the pivot the camera orbits around in ORBIT mode.
		vec3 m_pivotRot = { 0.0f, 0.0f, 0.0f };				// the direction from the pivot the camera is in ORBIT mode.
		f32 m_distance = 8.0f;								// the distance from the pivot.

		f32 m_Speed = 10.0f;								// TODO: rethink this entire thing.

	};

} // MK