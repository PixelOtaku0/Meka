#pragma once

#include <Meka/Meka.hpp>
#include <EditorPanel.hpp>
#include <IconsFontAwesome7.h>
#include <imgui.h>

namespace mk {

	class PropertiesPanel : public EditorPanel {
	public:
		PropertiesPanel(EditorContext* context);
		virtual void draw() override;

	private:

		template<typename T>
		void drawComponent(const char* name, Entity& e, std::function<void(Entity&, T&)> func = nullptr) {

			ImGuiTreeNodeFlags treeNodeFlags = 0;
			treeNodeFlags |= ImGuiTreeNodeFlags_DefaultOpen;
			treeNodeFlags |= ImGuiTreeNodeFlags_SpanAvailWidth;
			treeNodeFlags |= ImGuiTreeNodeFlags_FramePadding;

			T* ptrComponent = e.TryGetComponent<T>();
			if (ptrComponent) {

				// ID unique to this component specific type
				u64 __id = typeid(T).hash_code();

				// draw the tree node
				T& component = *ptrComponent;
				if (ImGui::TreeNodeEx((void*)__id, treeNodeFlags, name)) {

					bool componentRemoved = false;
					
					// open popup on right click.
					const char* popupID = "ComponentRemovePopup";
					if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) ImGui::OpenPopup(popupID);
					if (ImGui::BeginPopup(popupID)) {
						
						ImGui::Text("Remove Component???");
						ImGui::Spacing();

						if (ImGui::Button("Y")) {
							e.RemoveComponent<T>();
							componentRemoved = true;
							ImGui::CloseCurrentPopup();
						}
						ImGui::SameLine();
						if (ImGui::Button("N")) {
							ImGui::CloseCurrentPopup();
						}

						ImGui::EndPopup();
					}

					if (func && !componentRemoved) func(e, component);
					ImGui::TreePop();
				}
			}

			ImGui::Spacing();
		}

	private:
		AssetHandle edtMaterial = {};

	};

} // mk