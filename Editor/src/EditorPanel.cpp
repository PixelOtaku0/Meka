#include <EditorPanel.hpp>
#include <Editor.hpp>
#include <imgui.h>

namespace mk {

	void EditorPanelManager::registerPanel(str name, PanelDrawFn drawFn, bool isContextual) {

		// create a new panel
		EditorPanel panel = {};
		panel.name = name;
		panel.index = m_panels.size();
		panel.drawFn = drawFn;
		panel.isOpen = true;
		panel.isContextual = isContextual;

		// push panel into the Panels vector
		m_panels.push_back(panel);
	}
	void EditorPanelManager::setPanelOpen(str name, bool isOpen) {
		for (auto& panel : m_panels) {
			if (panel.name == name) {
				panel.isOpen = isOpen;
				return;
			}
		}
	}
	void EditorPanelManager::closeContextualPanels() {
		for (auto& panel : m_panels) {
			if (panel.isContextual) {
				panel.isOpen = false;
			}
		}
	}
	void EditorPanelManager::drawMenu() {
		if (ImGui::BeginMenu("panels")) {
			for (auto& panel : m_panels)
				ImGui::MenuItem(panel.name.c_str(), nullptr, &panel.isOpen);
			ImGui::EndMenu();
		}
	}
	void EditorPanelManager::drawAll(struct EditorContext* context) {

		// Go through every registered panel
		for (auto& panel : m_panels) {

			if (panel.isOpen) {
				const char* name = panel.name.c_str();

				{
					// Add a scope profiler
					ProfileScope(name);

					// Draw the panel
					if (ImGui::Begin(name, panel.isContextual ? &panel.isOpen : nullptr)) {
						if (ImGui::IsWindowHovered()) {
							context->focused = panel.index;
						}
						panel.drawFn(context);
					}
					ImGui::End();
				}
			}
		}
	}

} // mk