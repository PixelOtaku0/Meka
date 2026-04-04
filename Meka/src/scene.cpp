#include <scene.hpp>
#include <components.hpp>

namespace MK {

	Entity::Entity(entt::entity id, Scene* scn)
		: m_id(id), m_scene(scn) {}

	Entity Scene::creatEntity() {
		return Entity(m_registry.create(), this);
	}
	void Scene::destroyEntity(Entity entity) {
		m_registry.destroy(entity.m_id);
	}
	entt::registry& Scene::get() {
		return m_registry;
	}

	
	void Scene::Init() {
		rp3d::PhysicsWorld::WorldSettings settings = {};
		settings.gravity = rp3d::Vector3(0.0f, -19.6f, 0.0f);

		physicsWorld = physicsCommon.createPhysicsWorld();
	}
	void Scene::Shutdown() {
		physicsCommon.destroyPhysicsWorld(physicsWorld);
	}
	void Scene::OnUpdate(f64 dt) {

		// Update the scripts
		for (auto [entity, script] : m_registry.view<ScriptComponent>().each()) {
			if (!script.script) continue;

			// If the entity is null, save entity handle then call 'OnCreate()'
			if (!script.script->m_entity) {
				script.script->m_entity = { entity, this };
				script.script->OnCreate();
			}

			script.script->OnUpdate(dt);
		}

		// Update the physics world
		acc += dt;
		while (acc >= PhysicsTimeStep) {
			physicsWorld->update(PhysicsTimeStep);
			acc -= PhysicsTimeStep;
		}

		// Update the rigid bodies
		for (auto [entity, rigidBody, transform] : m_registry.view<RigidBodyComponent, TransformComponent>().each()) {

			// Get the Transform matrix.
			mat4 Transform = mat4(1.0f);
			rigidBody.body->getTransform().getOpenGLMatrix(glm::value_ptr(Transform));

			// Decompose Transform matrix.
			DecomposeMat4(transform.position, transform.rotation, transform.scale, Transform);
		}
	}

} // Mk