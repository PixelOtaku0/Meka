#pragma once

#include "config.hpp"
#include <entt/entt.hpp>
#include <reactphysics3d/reactphysics3d.h>

namespace MK {

	class Entity;

	static constexpr f64 PhysicsTimeStep = 1.0 / 30.0;

	// Contains the entities within the world
	class Scene {
	public:
		Scene() = default;

		// Create a new entity.
		Entity creatEntity();

		// Delete an entity.
		void destroyEntity(Entity entity);

		// Get the registry.
		entt::registry& get();

		void Init();
		void Shutdown();
		void OnUpdate(f64 dt);

		// Physics
		rp3d::PhysicsCommon physicsCommon;
		rp3d::PhysicsWorld* physicsWorld = nullptr;

	private:

		// Entity registry
		entt::registry m_registry;
		friend class Entity;

		// Physics Accumulator.
		f64 acc = 0.0f;
	};



	// An object that can contain components and can be used in systems. It is really just an identifier into an ECS registry.
	class Entity {
	public:
		Entity() = default;
		Entity(entt::entity id, Scene* scn);

		//====> Templated API

        // Add a component of type 'T' to the current entity.
		template<typename T, typename ... Args>
		T& AddComponent(Args&&... args) {
			m_assert(!HasComponent<T>(), "Can not add the component to the entity");
			return m_scene->m_registry.emplace<T>(m_id, std::forward<Args>(args)...);
		}

		// Get the component of type 'T' from the entity.
		template<typename T>
		T& GetComponent() {
			m_assert(HasComponent<T>(), "Component does not exist");
			return m_scene->m_registry.get<T>(m_id);
		}

		// Remove a component of type 'T' from the component.
		template<typename T>
		void RemoveComponent() {
			m_assert(HasComponent<T>(), "Cannot remove an entity that does not exist in the first place.");
			m_scene->m_registry.remove<T>(m_id);
		}

		// Check if the entity has a component of type 'T'
		template<typename T>
		bool HasComponent() {
			return m_scene->m_registry.all_of<T>(m_id);
		}

		//====> Operator overloads

		operator bool() const { return m_id != entt::null; }
		operator u32() const { return (u32)m_id; }
		operator entt::entity() const { return m_id; }

		inline bool operator==(const Entity& other) const {
			return (m_id == other.m_id) && (m_scene == other.m_scene);
		}
		inline bool operator!=(const Entity& other) const {
			return !((*this) == other);
		}

	private:
		entt::entity m_id = entt::null;
		Scene* m_scene = nullptr;
		friend class Scene;
	};

} // MK