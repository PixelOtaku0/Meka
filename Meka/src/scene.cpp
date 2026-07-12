#include <scene.hpp>
#include <components.hpp>

namespace MK {


	Scene::Scene() {

		// create the root component. so the scene is guaranteed to have a root.
		auto e = creatEntity();
		e.GetComponent<TagComponent>().tag = "Root";
		m_root = e.m_id;

		std::cout << "Scene::Scene() -> \033[31m" << (std::intptr_t)this << "\033[0m\n";
	}
	Scene::~Scene() {
		std::cout << "Scene::~Scene() -> \033[31m" << (std::intptr_t)this << "\033[0m\n";
	}

	Entity Scene::creatEntity() {
		Entity e = { m_registry.create(), this };

		e.AddComponent<TagComponent>();				// Add the "Tag" component in order to give the entity a name.
		e.AddComponent<TransformComponent>();		// Add the "Transform" component in order to give the entity a position, orientation, and scale.
		e.AddComponent<NodeComponent>();			// Add the "Node" component in order to establish relationships between entities.

		return e;
	}
	void Scene::destroyEntity(Entity entity) {
		m_registry.destroy(entity.m_id);
	}
	entt::registry& Scene::get() {
		return m_registry;
	}
	Entity Scene::getRoot() {
		return { m_root, this };
	}

	
	void Scene::Init() {
		// rp3d::PhysicsWorld::WorldSettings settings = {};
		// physicsWorld = physicsCommon.createPhysicsWorld();
	}
	void Scene::Shutdown() {
		// physicsCommon.destroyPhysicsWorld(physicsWorld);
		// physicsWorld = nullptr;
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
		// while (acc >= PhysicsTimeStep) {
		// 	physicsWorld->update(PhysicsTimeStep);
		// 	acc -= PhysicsTimeStep;
		// }

		// Update the rigid bodies
		// for (auto [id, rigidBody, transform] : m_registry.view<RigidBodyComponent, TransformComponent>().each()) {

			// get the transformations.
		//	rp3d::Transform BodyTransform = rigidBody.body->getTransform();
		//	rp3d::Vector3 BodyPosition = BodyTransform.getPosition();
		//	rp3d::Quaternion BodyOrientation = BodyTransform.getOrientation();

			// update the TransformComponent.
		//	transform.position = vec3(BodyPosition.x, BodyPosition.y, BodyPosition.z);
		//	transform.orientation = quat(BodyOrientation.w, BodyOrientation.x, BodyOrientation.y, BodyOrientation.z);

		//}

	}

} // Mk