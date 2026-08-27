#include <systems/projectManager.hpp>
#include <components.hpp>
#include <scene.hpp>

namespace mk {


	Scene::Scene() {

		// create the root component. so the scene is guaranteed to have a root.
		auto e = creatEntity();
 		e.GetComponent<TagComponent>().tag = "Root";
		m_root = e.m_id;
		
	}
	Scene::~Scene() {}

	Entity Scene::creatEntity() {
		
		u64 serializeID = ProjectManager::allocateEntityID();					// Allocate a persistant SerializeID for the entity
		Entity e = creatEntity( serializeID );									// Create the Entity

		return e;
	}
	Entity Scene::creatEntity(u64 serializeID) {

		entt::entity runtimeID = m_registry.create();							// Generate Runtime ID for the entity
		Entity e = { runtimeID, this };											// Create the Entity

		m_RuntimeID_To_SerializeID.emplace((u32)runtimeID, serializeID);		// Map the RuntimeID to the SerializeID
		m_SerializeID_To_RuntimeID.emplace(serializeID, (u32)runtimeID);		// Map the SerializeID to the RuntimeID

		e.AddComponent<TagComponent>();											// Add the "Tag" component in order to give the entity a name.
		e.AddComponent<TransformComponent>();									// Add the "Transform" component in order to give the entity a position, orientation, and scale.
		e.AddComponent<NodeComponent>();										// Add the "Node" component in order to establish relationships between entities.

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
	u64 Scene::getSerializeID(u32 runtimeID) {
		auto it = m_RuntimeID_To_SerializeID.find(runtimeID);
		return (it != m_RuntimeID_To_SerializeID.end()) ? it->second : 0;
	}
	u32 Scene::getRuntimeID(u64 serializeID) {
		auto it = m_SerializeID_To_RuntimeID.find(serializeID);
		return (it != m_SerializeID_To_RuntimeID.end()) ? it->second : 0;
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