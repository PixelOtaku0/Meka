#include <scene.hpp>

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

} // Mk