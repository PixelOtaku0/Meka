#pragma once

#include <core.hpp>
#include <utils.hpp>

#include <entt/entt.hpp>

namespace mk {

	class Scene;
	class Entity;

	static constexpr f64 PhysicsTimeStep = 1.0 / 60.0;

	// Contains the entities within the world
	class Scene {
		friend class Entity;
		friend class SceneSerializer;
	public:
		Scene();
		~Scene();
		Scene(const Scene&) = delete;
		Scene& operator=(const Scene&) = delete;
		Scene(Scene&&) = delete;
		Scene& operator=(Scene&&) = delete;
		
		Entity creatEntity();					// create a brand new entity
		Entity creatEntity(u64 serializeID);	// create a new entity with an existing ID from the project

		// Delete an entity.
		void destroyEntity(Entity entity);
		Entity getRoot();

		// Get the registry.
		entt::registry& get();

		u64 getSerializeID(u32 runtimeID);
		u32 getRuntimeID(u64 serializeID);

		void Init();
		void Shutdown();
		void OnUpdate(f64 dt);

	private:

		// Entity registry
		entt::registry m_registry;
		entt::entity m_root;

		// Serialization
		std::unordered_map<u32, u64> m_RuntimeID_To_SerializeID;
		std::unordered_map<u64, u32> m_SerializeID_To_RuntimeID;

		// Physics Accumulator.
		f64 acc = 0.0f;
	};

	class Entity {
		friend class Scene;
	public:
		Entity() = default;
		Entity(entt::entity id, Scene* scn) : m_id(id), m_scene(scn) {}

		template<typename T, typename ... Args>
		T& AddComponent(Args&&... args) {
			MK_ASSERT(!HasComponent<T>(), "Entity", "Entity already has component!");
			return m_scene->m_registry.emplace<T>(m_id, std::forward<Args>(args)...);
		}

		template<typename T, typename ... Args>
		T& AddOrReplaceComponent(Args&&... args) {
			return m_scene->m_registry.emplace_or_replace<T>(m_id, std::forward<Args>(args)...);
		}

		template<typename T>
		T& GetComponent() {
			MK_ASSERT(HasComponent<T>(), "Entity", "Entity does not have component!");
			return m_scene->m_registry.get<T>(m_id);
		}

		template<typename T>
		const T& GetComponent() const {
			MK_ASSERT(HasComponent<T>(), "Entity", "Entity does not have component!");
			return m_scene->m_registry.get<T>(m_id);
		}

		// Returns nullptr if the component doesn't exist. Super handy!
		template<typename T>
		T* TryGetComponent() {
			return m_scene->m_registry.try_get<T>(m_id);
		}

		template<typename T>
		void RemoveComponent() {
			MK_ASSERT(HasComponent<T>(), "Entity", "Entity does not have component to remove!");
			m_scene->m_registry.remove<T>(m_id);
		}

		template<typename T>
		bool HasComponent() const {
			return m_scene && m_scene->m_registry.all_of<T>(m_id);
		}

		// Use explicit for the u32 to avoid accidental conversions
		explicit operator u32() const { return (u32)m_id; }
		operator entt::entity() const { return m_id; }
		operator bool() const { return m_id != entt::null && m_scene != nullptr; }

		bool operator==(const Entity& other) const {
			return m_id == other.m_id && m_scene == other.m_scene;
		}

	private:
		entt::entity m_id{ entt::null };
		Scene* m_scene{ nullptr };
	};

} // mk