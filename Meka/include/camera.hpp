#pragma once

#include "config.hpp"
#include <glm/glm.hpp>

namespace MK {

	struct Cam {
		Cam() = default;

		bool delta = false;

		f32 asp = 1.0f;
		f32 fov = 1.0f;
		f32 near_clip = 1.0f;
		f32 far_clip = 1.0f;

		vec3 local_pos = { 0.0f, 0.0f, 0.0f };
		vec3 local_rotation = { 0.0f, 0.0f, 0.0f };

		void Recalculate();
		mat4 GetProj();

	private:
		mat4 m_projection = { 1.0f };
	};

} // MK