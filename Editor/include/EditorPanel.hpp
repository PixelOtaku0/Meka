#pragma once

#include <Meka/Meka.hpp>

namespace mk {

	// A function that draws a panel
	using PanelDrawFn = std::function<void(struct EditorContext*)>;

	// contains state of a generic panel
	struct EditorPanel {
		bool isOpen = false;								// is the panel opened???
		bool isContextual = false;							// is the panel contextual??? (does it depend on something being selected???)
		str name = "Panel";									// panel name (will show up on the tab-bar and will be used by ImGui to identify the window)
		i32 index = -1;										// the index of the panel in the `EditorPanelManager`'s registry. -1 is an invalid index
		PanelDrawFn drawFn = nullptr;						// the panel's draw function, will determine what shows up on the panel

		EditorPanel() = default;
	};


	// manages all the panels
	class EditorPanelManager {
	public:
		EditorPanelManager() = default;

		// Add a panel into the registry
		void registerPanel(str name, PanelDrawFn drawFn, bool isContextual = false);

		// Set a panel's open state to true/false
		void setPanelOpen(str name, bool isOpen);

		// Close all contextual panels
		void closeContextualPanels();

		// draw the menu (preferably should be called after 'ImGui::MenuBar(...)')
		void drawMenu();

		// draw all open panels
		void drawAll(struct EditorContext* context);

	private:
		std::vector<EditorPanel> m_panels;
	};

} // mk