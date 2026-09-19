#include <Editor.hpp>
#include <SceneHierarchyPanel.hpp>
#include <IconsFontAwesome7.h>
#include <imgui.h>

namespace mk {

	void drawNode(EditorContext* context, Entity e);
	void deleteNode(EditorContext* context, Entity e);
	void addChild(EditorContext* context, Entity e);


	void drawNode(EditorContext* context, Entity e) {
		auto& tag = e.GetComponent<TagComponent>().tag;
		auto& node = e.GetComponent<NodeComponent>();

		ImGuiTreeNodeFlags treeNodeFlags = 0;
		treeNodeFlags |= ImGuiTreeNodeFlags_DefaultOpen;
		treeNodeFlags |= ImGuiTreeNodeFlags_SpanAvailWidth;																// Should fill up all available horizontal space instead of being limited to the size of the text.
		treeNodeFlags |= ImGuiTreeNodeFlags_DrawLinesToNodes;															// Should draw heirarchy lines from parent to child nodes.
		treeNodeFlags |= ((context->selectedEntity == e) ? ImGuiTreeNodeFlags_Selected : 0);							// Should be highlighted if the entity is selected.
		treeNodeFlags |= (node.children.empty() ? ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen : 0);	// Should have a tree if the entity has children.

		// The node can only be expanded if this is not empty.
		u32 id = (u32)e;
		bool treeOpened = ImGui::TreeNodeEx((void*)(u64)id, treeNodeFlags, "%s", tag.c_str()) && !node.children.empty();

		// select the entity on right click.
		if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) context->selectedEntity = e;

		// open popup on left click.
		str popupIDstr = std::format("EntityOptionsPopup_{}", id);
		const char* popupID = popupIDstr.c_str();

		if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) {
			ImGui::OpenPopup(popupID);
		}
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
						case 0: addChild(context, e); break;
						case 1: context->entityDeleteQueue.push_back(e); break;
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
		if (context->selectedEntity == e && Input::IsKeyPressed(KEY_LEFT_CTRL) && Input::IsKeyJustPressed(KEY_X)) context->entityDeleteQueue.push_back(e);

		// draw children if the tree is opened
		if (treeOpened) {
			for (auto& child : node.children) drawNode(context, child);
			// println("calling TreePop in {} at {}", __FILE__, __LINE__);
			ImGui::TreePop();

		}

	}
	void deleteNode(EditorContext* context, Entity e) {
		auto& node = e.GetComponent<NodeComponent>();

		// TODO: Patch the errors related to deleting expanded nodes.

		// recursively delete the children first.
		for (auto& child : node.children) deleteNode(context, child);

		// remove the current node from the parent child list.
		if (node.parent) {
			auto& siblings = node.parent.GetComponent<NodeComponent>().children;
			auto it = std::find(std::begin(siblings), std::end(siblings), e);
			if (it != siblings.end()) siblings.erase(it);
		}

		// if the entity was selected, deselect it.
		if (context->selectedEntity == e) context->selectedEntity = {};

		// finally, destroy this entity.
		context->scene->destroyEntity(e);
	}
	void addChild(EditorContext* context, Entity e) {
		Entity child = context->scene->creatEntity();
		child.GetComponent<NodeComponent>().parent = e;
		e.GetComponent<NodeComponent>().children.push_back(child);
	}

	void SceneHierarchyPanelDraw(EditorContext* context) {

		if (ImGui::IsWindowHovered()) context->focused = Panel::SceneHeirarchy;

		// deselect selected entity.
		if (ImGui::IsMouseClicked(0) && ImGui::IsWindowHovered())
			context->selectedEntity = {};

		// draw the scene heirarchy starting from the root node.
		drawNode(context, context->scene->getRoot());

		// delete entities in the 'delete queue'.
		while (!context->entityDeleteQueue.empty()) {

			// get the entity and pop it from the deletion queue.
			Entity e = context->entityDeleteQueue.front();
			context->entityDeleteQueue.pop_front();
			if (e != context->scene->getRoot()) deleteNode(context, e);	// TODO: show some kind of error.
		}
	}

} // mk