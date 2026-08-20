#include <scene.hpp>
#include <components.hpp>

namespace mk {


	Scene::Scene() {

		// create the root component. so the scene is guaranteed to have a root.
		auto e = creatEntity();
 		e.GetComponent<TagComponent>().tag = "Root";
		m_root = e.m_id;
	}
	Scene::~Scene() {}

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
		
	}
	void Scene::Shutdown() {
		
	}
	void Scene::OnUpdate(f64 dt) {

		// Update the scripts
		for (auto [id, script] : m_registry.view<ScriptComponent>().each()) {

			// if the script isn't bound to a script object, just ignore it.
			if (!script.script) continue;

			/*
			The script object needs a reference to the entity in order to have access to it's members
			and manipulate it. If the entity reference is null, store the entity reference in the script
			object then call the `OnCreate()` method.
			*/
			if (!script.script->m_entity) {
				script.script->m_entity = { id, this };
				script.script->OnCreate();
			}

			// call script's 'OnUpdate()' method
			script.script->OnUpdate(dt);
			
		}

	}

} // Mk