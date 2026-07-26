#include <Editor.hpp>
#include <SceneHierarchyPanel.hpp>
#include <IconsFontAwesome7.h>
#include <imgui.h>

namespace MK {

	SceneHierarchyPanel::SceneHierarchyPanel(EditorContext* context) : EditorPanel(context) {}

	void SceneHierarchyPanel::draw() {
		if (ImGui::Begin("SceneHeirachy")) {

			if (ImGui::IsWindowHovered()) m_context->focused = Panel::SceneHeirarchy;

			ImGui::Text("Current Selected Entity: %d", (u32)m_context->selectedEntity);

			// deselect selected entity.
			if (ImGui::IsMouseClicked(0) && ImGui::IsWindowHovered())
				m_context->selectedEntity = {};

			// draw the scene heirarchy starting from the root node.
			drawNode(m_context->scene->getRoot());

			// delete entities in the 'delete queue'.
			while (!m_entityDeleteQueue.empty()) {

				// get the entity and pop it from the deletion queue.
				Entity e = m_entityDeleteQueue.front();
				m_entityDeleteQueue.pop();
				if (e != m_context->scene->getRoot()) deleteNode(e);	// TODO: show some kind of error.
			}
		}
		ImGui::End();
	}
	void SceneHierarchyPanel::drawNode(Entity e) {
		auto& tag = e.GetComponent<TagComponent>().tag;
		auto& node = e.GetComponent<NodeComponent>();

		str name = tag + " (" + std::to_string((u32)e) + ")";

		ImGuiTreeNodeFlags treeNodeFlags = 0;
		treeNodeFlags |= ImGuiTreeNodeFlags_SpanAvailWidth;																// Should fill up all available horizontal space instead of being limited to the size of the text.
		treeNodeFlags |= ImGuiTreeNodeFlags_DrawLinesToNodes;															// Should draw heirarchy lines from parent to child nodes.
		treeNodeFlags |= ((m_context->selectedEntity == e) ? ImGuiTreeNodeFlags_Selected : 0);							// Should be highlighted if the entity is selected.
		treeNodeFlags |= (node.children.empty() ? ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen : 0);	// Should have a tree if the entity has children.

		// The node can only be expanded if this is not empty.
		bool treeOpened = ImGui::TreeNodeEx((void*)(u64)(u32)e, treeNodeFlags, "%s", name.c_str()) && !node.children.empty();

		// select the entity on right click.
		if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) m_context->selectedEntity = e;

		// open popup on left click.
		const char* popupID = str("EntityOptionsPopup" + std::to_string(static_cast<uint32_t>(e))).c_str();
		if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) ImGui::OpenPopup(popupID);
		if (ImGui::BeginPopup(popupID)) {

			// list of components.
			
			// TODO: Find a better way to do this, also add more options as necessary
			str AddChildText = str(ICON_FA_PLUS) + " Add Child";
			str DeleteText = str(ICON_FA_TRASH) + " Delete";

			const char* options[] = {
				AddChildText.c_str(),
				DeleteText.c_str()
			};
			bool selected = false;

			// options list window.
			if (ImGui::BeginChild("ComponentList", ImVec2(320, 240))) {
				
				// iterate over all the presets and pick something
				for (i32 i = 0; i < 2; i++) {
					if (ImGui::Selectable(options[i], selected)) {
						switch (i) {
						case 0: addChild(e); break;
						case 1: m_entityDeleteQueue.push(e); break;
						default: break;
						}

						ImGui::CloseCurrentPopup();
					}
				}
				ImGui::EndChild();
			}
			ImGui::EndPopup();
		}

		// check for node interactions (e.g. deletion)
		if (m_context->selectedEntity == e && Input::IsKeyPressed(KEY_LEFT_CTRL) && Input::IsKeyJustPressed(KEY_X)) m_entityDeleteQueue.push(e);

		// draw children if the tree is opened
		if (treeOpened) {
			for (auto& child : node.children) drawNode(child);
			ImGui::TreePop();

		}

	}
	void SceneHierarchyPanel::deleteNode(Entity e) {
		auto& node = e.GetComponent<NodeComponent>();

		// TODO: Patch the errors related to deleting expanded nodes.

		// recursively delete the children first.
		for (auto& child : node.children) deleteNode(child);

		// remove the current node from the parent child list.
		if (node.parent) {
			auto& siblings = node.parent.GetComponent<NodeComponent>().children;
			auto it = std::find(std::begin(siblings), std::end(siblings), e);
			if (it != siblings.end()) siblings.erase(it);
		}

		// if the entity was selected, deselect it.
		if (m_context->selectedEntity == e) m_context->selectedEntity = {};

		// finally, destroy this entity.
		m_context->scene->destroyEntity(e);
	}
	void SceneHierarchyPanel::addChild(Entity e) {
		Entity child = m_context->scene->creatEntity();
		child.GetComponent<NodeComponent>().parent = e;
		e.GetComponent<NodeComponent>().children.push_back(child);
	}

} // MK