#include <Editor.hpp>
#include <SceneHierarchyPanel.hpp>
#include <imgui.h>

namespace MK {

	SceneHierarchyPanel::SceneHierarchyPanel(EditorContext* context) : EditorPanel(context) {}

	void SceneHierarchyPanel::draw() {
		if (ImGui::Begin("SceneHeirachy")) {

			if (ImGui::IsWindowHovered()) m_context->focused = Panel::SceneHeirarchy;

			// add empty entity
			if (ImGui::Button("+"))
				m_context->scene->creatEntity();

			// deselect selected entity.
			if (ImGui::IsMouseClicked(0) && ImGui::IsWindowHovered())
				m_context->selectedEntity = {};

			// draw the existing entities in the scene. TODO: store some kind of root node thing in the 'Scene' object.

			// drawNode(m_context->scene->getRoot());

			for (auto [id, tag] : m_context->scene->get().view<TagComponent>().each()) { drawNode({ id, m_context->scene.get() }); }

			// delete entities in the 'delete queue'.
			while (!m_entityDeleteQueue.empty()) {

				// get the entity and pop it from the deletion queue.
				Entity e = m_entityDeleteQueue.front();
				m_entityDeleteQueue.pop();

				// if the entity was selected, deselect it.
				if (m_context->selectedEntity == e) m_context->selectedEntity = {};

				// finally, destroy the entity.
				m_context->scene->destroyEntity(e);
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
		treeNodeFlags |= ((m_context->selectedEntity == e) ? ImGuiTreeNodeFlags_Selected : 0);

		bool expanded = ImGui::TreeNodeEx((void*)(u64)(u32)e, treeNodeFlags, "%s", tag.c_str());
		if (ImGui::IsItemClicked()) m_context->selectedEntity = e;

		// check for node interactions (e.g. deletion)
		if (m_context->selectedEntity == e && Input::IsKeyPressed(KEY_LEFT_CTRL) && Input::IsKeyJustPressed(KEY_X)) {
			m_entityDeleteQueue.push(e);
		}

		// draw children if expanded
		if (expanded) {
			ImGui::Text("children would go here");
			
			// end the current tree node. you can only pop from the tree if it was expanded at some point.
			ImGui::TreePop();

		}

	}

} // MK