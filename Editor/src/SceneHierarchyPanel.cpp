#include <SceneHierarchyPanel.hpp>
#include <imgui.h>

namespace MK {

	SceneHierarchyPanel::SceneHierarchyPanel(Entity& selectedEntity) : m_selectedEntity(selectedEntity) {}

	void SceneHierarchyPanel::setContext(Ref<Scene> scene) {
		m_scene = scene;
	}
	void SceneHierarchyPanel::draw() {
		if (ImGui::Begin("SceneHeirachy")) {

			// add empty entity
			if (ImGui::Button("+"))
				m_scene->creatEntity();

			// deselect selected entity.
			if (ImGui::IsMouseClicked(0) && ImGui::IsWindowHovered())
				m_selectedEntity = {};

			// open the 'add component' popup.
			if (Input::IsKeyPressed(KEY_LEFT_CTRL) && Input::IsKeyJustPressed(KEY_A))
				ImGui::OpenPopup("AddComponentMenu");

			if (ImGui::BeginPopup("AddComponentMenu")) {
				drawAddComponentPopup();
				ImGui::EndPopup();
			}

			// draw the existing entities in the scene. TODO: store some kind of root node thing in the 'Scene' object.
			for (auto [id, tag] : m_scene->get().view<TagComponent>().each()) {
				drawNode({ id, m_scene.get() });
			}

			// delete entities in the 'delete queue'.
			while (!m_entityDeleteQueue.empty()) {

				// get the entity and pop it from the deletion queue.
				Entity e = m_entityDeleteQueue.front();
				m_entityDeleteQueue.pop();

				// if the entity was selected, deselect it.
				if (m_selectedEntity == e) m_selectedEntity = {};

				// finally, destroy the entity.
				m_scene->destroyEntity(e);

			}

		}
		ImGui::End();
	}
	void SceneHierarchyPanel::drawNode(Entity e) {
		auto& tag = e.GetComponent<TagComponent>().tag;

		ImGuiTreeNodeFlags treeNodeFlags = 0;
		treeNodeFlags |= ImGuiTreeNodeFlags_OpenOnArrow;
		treeNodeFlags |= ImGuiTreeNodeFlags_FramePadding;
		treeNodeFlags |= ImGuiTreeNodeFlags_SpanAvailWidth;
		treeNodeFlags |= ((m_selectedEntity == e) ? ImGuiTreeNodeFlags_Selected : 0);

		bool expanded = ImGui::TreeNodeEx((void*)(u64)(u32)e, treeNodeFlags, "%s", tag.c_str());
		if (ImGui::IsItemClicked()) m_selectedEntity = e;

		// check for node interactions (e.g. deletion)
		if (m_selectedEntity == e && Input::IsKeyPressed(KEY_LEFT_CTRL) && Input::IsKeyJustPressed(KEY_X)) {
			m_entityDeleteQueue.push(e);
		}

		// draw children if expanded
		if (expanded) {
			ImGui::Text("children would go here");
			
			// end the current tree node. you can only pop from the tree if it was expanded at some point.
			ImGui::TreePop();

		}

	}
	void SceneHierarchyPanel::drawAddComponentPopup() {

		// titlebar.
		ImGui::Text("Pick a compoenent");
		ImGui::Separator();

		// list of components.
		const char* components[] = { "Camera", "Light", "Model", "RigidBody", "Collider", "Script" };	// TODO: find a more centralized place for this.
		bool selected = false;

		// component list window.
		if (ImGui::BeginChild("ComponentList", ImVec2(320, 480))) {

			// iterate over all the presets and pick something
			for (i32 i = 0; i < 6; i++) {
				if (ImGui::Selectable(components[i], selected)) {
					std::cout << "selected the : '" << components[i] << "'\n";
					ImGui::CloseCurrentPopup();
				}
			}

			ImGui::EndChild();
		}
	}

} // MK