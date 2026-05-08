#pragma once

#include <Meka/Meka.hpp>

namespace MK {

	struct EditorContext;

	class SceneHierarchyPanel {
	public:
		SceneHierarchyPanel() = delete;
		SceneHierarchyPanel(EditorContext* context);

		~SceneHierarchyPanel() = default;
		SceneHierarchyPanel(const SceneHierarchyPanel&) = delete;
		SceneHierarchyPanel& operator=(const SceneHierarchyPanel&) = delete;
		SceneHierarchyPanel(SceneHierarchyPanel&&) noexcept = delete;
		SceneHierarchyPanel& operator=(SceneHierarchyPanel&&) noexcept = delete;

		void draw();

	private:
		void drawNode(Entity e);

	private:
		EditorContext* m_context;

		// deleted entities queue.
		std::queue<Entity> m_entityDeleteQueue;
	};

} // MK