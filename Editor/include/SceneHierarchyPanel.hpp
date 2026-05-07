#pragma once

#include <Meka/Meka.hpp>

namespace MK {

	class SceneHierarchyPanel {
	public:
		SceneHierarchyPanel() = delete;
		SceneHierarchyPanel(Entity& selectedEntity);

		~SceneHierarchyPanel() = default;
		SceneHierarchyPanel(const SceneHierarchyPanel&) = delete;
		SceneHierarchyPanel& operator=(const SceneHierarchyPanel&) = delete;
		SceneHierarchyPanel(SceneHierarchyPanel&&) noexcept = delete;
		SceneHierarchyPanel& operator=(SceneHierarchyPanel&&) noexcept = delete;

		void setContext(Ref<Scene> scene);
		void draw();

	private:
		void drawNode(Entity e);
		void drawAddComponentPopup();

	private:
		Entity& m_selectedEntity;
		Ref<Scene> m_scene = nullptr;

		std::queue<Entity> m_entityDeleteQueue;
	};

} // MK