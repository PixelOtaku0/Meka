#include <SceneHierarchyPanel.hpp>
#include <imgui.h>

namespace MK {

	SceneHierarchyPanel::SceneHierarchyPanel(Entity& selectedEntity) : m_selectedEntity(selectedEntity) {}

	void SceneHierarchyPanel::setContext(Ref<Scene> scene) {
		m_scene = scene;
	}
	void SceneHierarchyPanel::draw() {
		if (ImGui::Begin("SceneHeirachy")) {

			// draw existing nodes
			for (auto [id, tag] : m_scene->get().view<TagComponent>().each()) {
				drawNode({ id, m_scene.get() });
			}

			// create node
		}
		ImGui::End();
	}
	void SceneHierarchyPanel::drawNode(Entity e) {
		auto& tag = e.GetComponent<TagComponent>().tag;
		ImGui::Text(tag.c_str());
	}

} // MK