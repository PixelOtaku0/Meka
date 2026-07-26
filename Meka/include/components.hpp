#pragma once

#include "core.hpp"
#include "assets.hpp"
#include "scripts.hpp"
#include <reactphysics3d/reactphysics3d.h>

namespace MK {

	// These act like a your 'eyes' in the game world. It contains the FOV, clipping info, projection, etc. all required for the renderer to know what to draw and from what vantage point.
	struct CameraComponent {

		bool delta = false;
		bool is_primary = false;
		bool is_movable = false;
		bool is_rotatable = false;

		f32 asp = 1.0f;
		f32 fov = 1.0f;
		f32 near_clip = 1.0f;
		f32 far_clip = 1.0f;
		
		CameraComponent() = default;
		
		mat4 GetProj();
		
	private:
		void Recalculate();

	private:
		mat4 m_projection = { 1.0f };
	};


	// Used to give a name that is not necesserily universally unique. Added by default
	struct TagComponent {
		str tag = "Unnamed";

		TagComponent() = default;
		TagComponent(const str& tag);
	};

	// Used to establish relationships within the scene heirarchy.
	struct NodeComponent {
		Entity parent = {};
		std::vector<Entity> children;

		NodeComponent() = default;
	};


	// This describes 'where' and object is in space, it's orientation as well as it's scale.
	struct TransformComponent {
		vec3 position = vec3(0.0f);
		quat orientation = quat(1.0f, 0.0f, 0.0f, 0.0f);
		vec3 scale = vec3(1.0f);

		// euler angle cache (for editor UI). DO NOT UPDATE MANUALLY!!!
		vec3 eulerCache = vec3(0.0f, 0.0f, 0.0f);

		TransformComponent() = default;
		TransformComponent(const vec3& pos, const quat& orientation, const vec3& scale);
	};


	// Serves as a form of lighting for the scene
	struct LightComponent {
		
		u8 type = 0;				// 0 = DIRECTIONAL_LIGHT, 1 = POINT_LIGHT, 2 = SPOT_LIGHT
		bool enabled = true;
		float intensity = 0.0f;

		float spotLightAngle = 0.0f;
		float range = 0.0f;

		vec4 color = vec4(0.0f);

		LightComponent() = default;
	};


	// The 'visible skin' of the entity. This holds references to 3D geometry, textures, etc. that the renderer uses to draw the object on the screen.
	struct ModelComponent {
		AssetHandle handle = {};

		ModelComponent() = default;
		ModelComponent(const AssetHandle& handle);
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

	// Used for creating custom entity logic
	struct ScriptComponent {
		Ref<Script> script = nullptr;

		ScriptComponent() = default;

		template<typename T>
		void bind() {
			ASSERT((std::is_base_of_v<Script, T>), "Attempting to bind object that does not inherit from the 'Script' class");
			script = MakeRef<T>();
		}
	};

} // MK