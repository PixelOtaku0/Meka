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
		settings.gravity = rp3d::Vector3(0.0f, -19.62f, 0.0f);
		physicsWorld = physicsCommon.createPhysicsWorld();
	}
	void Scene::Shutdown() {
		physicsCommon.destroyPhysicsWorld(physicsWorld);
	}
	void Scene::OnUpdate(f64 dt) {

		acc += dt;
		while (acc >= timeStep) {
			physicsWorld->update(dt);
			acc -= timeStep;
		}

		for (auto [entity, rigidBody, transform] : m_registry.view<RigidBodyComponent, TransformComponent>().each()) {

			// Get the Transform matrix.
			mat4 Transform = mat4(1.0f);
			rigidBody.body->getTransform().getOpenGLMatrix(glm::value_ptr(Transform));

			// Decompose Transform matrix.
			DecomposeMat4(transform.position, transform.rotation, transform.scale, Transform);
		}
	}

} // Mk