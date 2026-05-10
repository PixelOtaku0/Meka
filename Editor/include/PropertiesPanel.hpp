#pragma once

#include <Meka/Meka.hpp>
#include <imgui.h>

namespace MK {

	struct EditorContext;

	class PropertiesPanel {
	public:
		PropertiesPanel() = delete;
		PropertiesPanel(EditorContext* context);

		~PropertiesPanel() = default;
		PropertiesPanel(const PropertiesPanel&) = delete;
		PropertiesPanel& operator=(const PropertiesPanel&) = delete;
		PropertiesPanel(PropertiesPanel&&) noexcept = delete;
		PropertiesPanel& operator=(PropertiesPanel&&) noexcept = delete;

		void draw();

	private:

		void drawAddComponentPopup();

		template<typename T>
		void drawComponent(const char* name, Entity& e, std::function<void(Entity&, T&)> func = nullptr) {

			ImGuiTreeNodeFlags treeNodeFlags = 0;
			treeNodeFlags |= ImGuiTreeNodeFlags_DefaultOpen;
			treeNodeFlags |= ImGuiTreeNodeFlags_Framed;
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
		}

		bool drawCheckBox(str label, bool& value);
		bool drawDragFloat(str label, f32& value, f32 resetValue = 0.0f);
		bool drawDragFloat3(str label, vec3& value, vec3 resetValue = vec3(0.0f, 0.0f, 0.0f));

	private:
		EditorContext* m_context;
	};

} // MK