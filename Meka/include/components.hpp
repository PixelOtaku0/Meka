#pragma once

#include <core.hpp>
#include <scripts.hpp>
#include <systems/physicsManager.hpp>
#include <systems/assetManager.hpp>


namespace mk {

	// These act like a your 'eyes' in the game world. It contains the FOV, clipping info, projection, etc. all required for the renderer to know what to draw and from what vantage point.
	struct CameraComponent {

		bool delta			= false;		// have any of the camera properties changed?
		bool is_ortho		= false;		// is the camera orthographic?
		bool is_primary		= false;		// is this the primary camera?
		bool is_movable		= false;		// is this camera moveable by the editor's camera controller?
		bool is_rotatable	= false;		// is this camera rotatable by the editor's camera controller?

		f32 asp				= 1.0f;			// the aspect ratio of the camera (width / height)
		f32 fov				= 60.0f;		// the field of view (in degrees)
		f32 zoom			= 1.0f;			// the zoom/height of the camera (orthographic camera)
		f32 near_clip		= 0.1f;			// the near clipping plane
		f32 far_clip		= 100.0f;		// the far clipping plane
		
		mat4 GetProj();
		
		CameraComponent() = default;

	private:
		void Recalculate();

	private:
		mat4 m_projection = { 1.0f };
	};


	// Used to give a name that is not necesserily universally unique. Added by default
	struct TagComponent {

		str tag = "Unnamed";				// the name of the entity, it does not need to be unique

		TagComponent() = default;
		TagComponent(const str& tag) : tag(tag) {}
	};

	// Used to establish relationships within the scene heirarchy.
	struct NodeComponent {
		Entity parent = {};
		std::vector<Entity> children;

		NodeComponent() = default;
	};


	// This describes 'where' and object is in space, it's orientation as well as it's scale.
	struct TransformComponent {

		// the transformations
		vec3 position = vec3(0.0f);
		quat orientation = quat(1.0f, 0.0f, 0.0f, 0.0f);
		vec3 scale = vec3(1.0f);

		// euler angle cache for rotations. DO NOT UPDATE MANUALLY!!!
		vec3 eulerCache = vec3(0.0f, 0.0f, 0.0f);

		TransformComponent() = default;
		TransformComponent(const vec3& pos, const quat& orientation, const vec3& scale) : position(pos), orientation(orientation), scale(scale) {}
	};


	// Serves as a form of lighting for the scene
	struct LightComponent {
		
		u32 type			= 0;				// the light type, 0 = DIRECTIONAL, 1 = POINT, and 2 = SPOT
		bool enabled		= true;				// should the light have an affect on the scene?

		float intensity		= 0.0f;				// the strength of the light
		float halfAngle		= 0.0f;				// the half angle of the spot light cone (spot light)
		float range			= 0.0f;				// the maximum distance the light can affect

		vec3 color			= vec3(0.0f);		// the color of the light

		LightComponent() = default;
	};


	// The 'visible skin' of the entity. This holds references to 3D geometry, textures, etc. that the renderer uses to draw the object on the screen.
	struct ModelComponent {
		
		AssetHandle handle = {};				// the handle of the model in the asset manager

		ModelComponent() = default;
		ModelComponent(const AssetHandle& handle) : handle(handle) {}
	};


	// ...
	struct RigidBodyComponent {

		enum class MotionType: u32 {
			STATIC,
			DYNAMIC,
			KINEMATIC
		};

		bool delta				= false;
		bool lockRotation		= false;

		MotionType motionType	= MotionType::DYNAMIC;
		f32 mass				= 1.0f;
		f32 friction			= 0.5f;
		f32 restitution			= 0.0f;
		f32 linearDamping		= 0.1f;
		f32 angualrDamping		= 0.1f;

		vec3 position			= { 0.0f, 0.0f, 0.0f };
		quat orientation		= { 1.0f, 0.0f, 0.0f, 0.0f };

		BodyID bodyID = {};						// the handle of the Jolt Body attached to the entity

		RigidBodyComponent();
		~RigidBodyComponent();
	};


	// ...
	struct ColliderComponent {

		enum class CollisionShape : u32 {
			SPHERE,
			BOX,
			CAPSULE,
			CYLINDER
		};

		CollisionShape shape = CollisionShape::BOX;

		vec3 halfExtents	= { 0.5f, 0.5f, 0.5f };
		f32 halfHeight		= 1.0f;
		f32 radius			= 0.5f;

		bool delta			= true;
		bool isTrigger		= false;

		ShapeRefC collider = nullptr;

		ColliderComponent() = default;
	};


	// Used for creating custom entity logic
	struct ScriptComponent {
		Ref<Script> script = nullptr;

		ScriptComponent() = default;

		template<typename T>
		void bind() {
			static_assert((std::is_base_of_v<Script, T>), "Attempting to bind object that does not inherit from the 'Script' class");
			script = MakeRef<T>();
		}
	};

} // mk