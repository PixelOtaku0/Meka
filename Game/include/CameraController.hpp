#pragma once

#include <Meka/Meka.hpp>
#include <Components.hpp>

namespace MK {

	class CamController {
	public:
		CamController() = default;
		void init();

		CameraComponent* activeCamera = nullptr;			// The current active camera.
		TransformComponent* activeTransform = nullptr;		// The current active camera transform.

		void OnUpdate(Ref<Scene>, f32 dt);					// Update the camera controller.

		vec3 getPos() const;
		bool ShiftLock() const;

		vec3 getForward() const;
		vec3 getRight() const;
		vec3 getUp() const;

		mat4 getProj() const;
		mat4 getView() const;

	private:
		CameraComponent m_camera;
		TransformComponent m_transform;

		vec3 m_forward =	{  0.0f,  0.0f, -1.0f };		// The forward direction of the camera
		vec3 m_right =		{  1.0f,  0.0f,  0.0f };		// The right direction of the camera
		vec3 m_up =			{  0.0f,  1.0f,  0.0f };		// The up vector of the camera (just gonna be the world up vector, roll might not be implemented).

		mat4 m_proj = mat4(1.0f);							// projection matrix
		mat4 m_view = mat4(1.0f);							// view matrix

		bool m_ShiftLock = false;
		f32 m_Speed = 10.0f;

	};

} // MK