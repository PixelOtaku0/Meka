#pragma once

#include <Meka/Meka.hpp>
#include "EditorPanel.hpp"

namespace MK {

	class SceneHierarchyPanel : public EditorPanel {
	public:
		SceneHierarchyPanel(EditorContext* context);
		void draw();

	private:
		void drawNode(Entity e);
		void deleteNode(Entity e);
		void addChild(Entity e);

	private:
		std::queue<Entity> m_entityDeleteQueue;		// deleted entities queue.
	};

} // MK