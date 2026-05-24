#pragma once

#include <Meka/Meka.hpp>
#include <Components.hpp>

namespace MK {

	class EditorCamController {
	public:

		enum class CamMode : u8 {
			ORBIT,
			PAN,
			FLY
		};

		EditorCamController() = default;
		void init(u32 width, u32 height);

		CameraComponent* activeCamera = nullptr;			// The current active camera.
		TransformComponent* activeTransform = nullptr;		// The current active camera transform.

		void update(Ref<Scene>, f32 dt);					// Update the camera controller.

		void updateAspect(Ref<Scene>, f32 asp);				// update the aspect ratio for all cameras
		
		bool ShiftLock() const;

		vec3 getPos() const;

		vec3 getForward() const;
		vec3 getRight() const;
		vec3 getUp() const;

		mat4 getProj() const;
		mat4 getView() const;

		CamMode getCamMode();
		void setCamMode(CamMode mode);

		void setPivot(vec3 pos);

	private:
		void updateDirVectors();

		void orbit(f32 dt);
		void pan(f32 dt);
		void fly(f32 dt);

	private:

		bool m_ShiftLock = false;							// is mouse captured?
		CamMode m_camMode = CamMode::ORBIT;					// determines how u change your vantage point. TODO: make functions to edit this.

		f32 m_speed = 10.0f;								// TODO: rethink this entire thing.
		f32 m_distance = 8.0f;								// the distance from the pivot.
		vec3 m_pivotPos = { 0.0f, 0.0f, 0.0f };				// the pivot the camera orbits around in ORBIT mode.
		vec3 m_pivotRot = { 0.0f, 0.0f, 0.0f };				// the direction from the pivot the camera is in ORBIT mode.
		
		vec3 m_forward = { 0.0f,  0.0f, -1.0f };			// The forward direction of the camera
		vec3 m_right = { 1.0f,  0.0f,  0.0f };				// The right direction of the camera
		vec3 m_up = { 0.0f,  1.0f,  0.0f };					// The up vector of the camera (just gonna be the world up vector, roll might not be implemented).

		mat4 m_proj = mat4(1.0f);							// projection matrix
		mat4 m_view = mat4(1.0f);							// view matrix

		CameraComponent m_camera;							// The editor camera
		TransformComponent m_transform;						// The editor camera's transform
	};

} // MK