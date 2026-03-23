#pragma once

#include <Meka/Meka.hpp>
#include <reactphysics3d/reactphysics3d.h>

namespace MK {

	// These act like a your 'eyes' in the game world. It contains the FOV, clipping info, projection, etc. all required for the renderer to know what to draw and from what vantage point.
	struct CameraComponent {
		Cam cam = {};
		
		bool is_primary = false;
		bool is_movable = false;

		CameraComponent(const Cam& camera = {});
	};


	// This describes 'where' and object is in space, it's orientation as well as it's scale.
	struct TransformComponent {
		vec3 position = vec3(0.0f);
		vec3 rotation = vec3(0.0f);
		vec3 scale = vec3(1.0f);

		TransformComponent() = default;
		TransformComponent(const vec3& pos, const vec3& rot, const vec3& scale);
	};


	// Serves as a form of lighting for the scene
	struct LightComponent {

		// Light types.
		enum class Type : u8 {
			DIRECT,
			POINT,
		};

		Type type = Type::DIRECT;

		vec3 direction = vec3(0.0f);			// The direction the light is facing (DIRECT LIGHT)

		f32 quadratic = 1.0f;					// The attenuity quadratic component (POINT LIGHT)
		f32 linear = 1.0f;						// The attenuity linear component (POINT LIGHT)
		f32 constant = 1.0f;					// The attenuity constant component (POINT LIGHT)
		vec3 position = vec3(0.0f);				// The Position of the light in world space (POINT LIGHT)

		vec3 color = vec3(1.0f);				// The light color.

		LightComponent() = default;
		LightComponent(f32 q, f32 l, f32 c, vec3 color);
	};


	// The 'visible skin' of the entity. This holds references to 3D geometry, textures, etc. that the renderer uses to draw the object on the screen.
	struct MeshComponent {
		AssetHandle handle = {};

		MeshComponent() = default;
		MeshComponent(const AssetHandle& handle);
	};


	// This contains infomation which directly affects how the entity will interact with the physics world.
	struct RigidBodyComponent {
		rp3d::RigidBody* body = nullptr;

		RigidBodyComponent() = default;
	};


	// Defines a simplified shape used to detect and resolve collisions with other objects in the physics world.
	struct ColliderComponent {
		rp3d::CollisionShape* collider = nullptr;

		ColliderComponent() = default;
	};

} // MK