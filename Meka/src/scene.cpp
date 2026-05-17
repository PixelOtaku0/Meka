#include <scene.hpp>
#include <components.hpp>

namespace MK {

	Entity Scene::creatEntity() {
		Entity e = { m_registry.create(), this };
		e.AddComponent<TagComponent>();
		e.AddComponent<TransformComponent>();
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

			// get the transformations.
			rp3d::Transform BodyTransform = rigidBody.body->getTransform();
			rp3d::Vector3 BodyPosition = BodyTransform.getPosition();
			rp3d::Quaternion BodyOrientation = BodyTransform.getOrientation();

			// update the TransformComponent.
			transform.position = vec3(BodyPosition.x, BodyPosition.y, BodyPosition.z);
			transform.orientation = quat(BodyOrientation.w, BodyOrientation.x, BodyOrientation.y, BodyOrientation.z);

		}

	}

} // Mk