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
			const rp3d::Transform& T = rigidBody.body->getTransform();
			const rp3d::Vector3& P = T.getPosition();

			transform.position.x = P.x;
			transform.position.y = P.y;
			transform.position.z = P.z;
		}
	}

} // Mk