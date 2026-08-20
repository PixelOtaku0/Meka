#pragma once

#include <Meka/Meka.hpp>
#include "EditorPanel.hpp"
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

				// draw the tree node
				T& component = *ptrComponent;
				if (ImGui::TreeNodeEx((void*)typeid(T).hash_code(), treeNodeFlags, name)) {
					if (func) func(e, component);
					ImGui::TreePop();
				}
			}

			ImGui::Spacing();
		}

		bool drawColorPicker3(str label, vec3& value);
		bool drawColorPicker4(str label, vec4& value);

		bool drawDropDown(str label, std::span<str> list, u64& selection, std::function<void()> func = nullptr);
		bool drawTextEdit(str label, str& value);
		bool drawCheckBox(str label, bool& value);
		bool drawDragFloat(str label, f32& value, f32 resetValue = 0.0f);
		bool drawDragFloat3(str label, vec3& value, vec3 resetValue = vec3(0.0f, 0.0f, 0.0f));

	private:

		AssetHandle edtMaterial = {};

	};

} // mk