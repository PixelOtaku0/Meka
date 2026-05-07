#include <scene.hpp>
#include <components.hpp>

namespace MK {

	Entity::Entity(entt::entity id, Scene* scn)
		: m_id(id), m_scene(scn) {}

	Entity Scene::creatEntity() {
		Entity e = { m_registry.create(), this };
		e.AddComponent<TagComponent>();
		return e;
	}
	void Scene::destroyEntity(Entity entity) {
		m_registry.destroy(entity.m_id);
	}
	entt::registry& Scene::get() {
		return m_registry;
	}

	
	void Scene::Init() {
		rp3d::PhysicsWorld::WorldSettings settings = {};
		physicsWorld = physicsCommon.createPhysicsWorld();
	}
	void Scene::Shutdown() {
		physicsCommon.destroyPhysicsWorld(physicsWorld);
	}
	void Scene::OnUpdate(f64 dt) {

		// Update the scripts
		for (auto [id, script] : m_registry.view<ScriptComponent>().each()) {

			// if the script isn't bound to a script object, just ignore it.
			if (!script.script) continue;

			// The script object needs a reference to entity to work.
			// If the entity reference is null, save entity handle then call script's 'OnCreate()' method
			if (!script.script->m_entity) {
				script.script->m_entity = { id, this };
				script.script->OnCreate();
			}

			// call script's 'OnUpdate()' method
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