#pragma once

#include <config.hpp>
#include <camera.hpp>

namespace MK {

	// A Component that describes a camera. To be used as a view into the world.
	struct CameraComponent {
		Cam cam = {};
		
		bool is_primary = false;
		bool is_movable = false;

		CameraComponent(const Cam& camera = {});
	};

	// A Component that describes how an object has been transformed within the world.
	struct TransformComponent {
		vec3 position;
		vec3 rotation;
		vec3 scale;

		TransformComponent(const vec3& pos = vec3(1.0f), const vec3& rot = vec3(1.0f), const vec3& scale = vec3(1.0f));
	};

} // MK