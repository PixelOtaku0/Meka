#pragma once

#include "../config.hpp"
#include "ui_widgets.hpp"

namespace MK::UI {

	// Constants
	constexpr u64 maxUIQuadCnt = 1000;					// Will change this a bit later.
	constexpr u64 maxUIVertCnt = 4000;					// maxUIQuadCnt * 4
	constexpr u64 maxUIIndexCnt = 6000;					// maxUIQuadCnt * 6

	// A point in a 2D space
	struct UIVert {
		std::array<f32, 2> position = { 0.0f, 0.0f };
		std::array<f32, 2> texcoord = { 0.0f, 0.0f };
		std::array<f32, 3> color = { 0.0f, 0.0f, 0.0f };
	};

	// All the geometry data for a frame.
	struct UIFrame {
		u32 quadCnt = 0;
		u32 vertCnt = 0;
		u32 indexCnt = 0;
		std::array<UIVert, maxUIVertCnt> vertices;
		std::array<u32, maxUIIndexCnt> indices;
	};

	// All the state information about a single UI element.
	struct UIState {

	};

	// A structure to be used to define the UI per frame.
	class UIContext {
	public:
		UIContext();

		void beginFrame(const Rect& rect);
		void endFrame(UI::UIFrame& frame);

		bool vbox();
		bool hbox();
		bool panel(const vec3& color = { 1.0f, 1.0f, 1.0f });
		bool overlay(const Rect& rect = { 0.0f, 0.0f, 16.0f, 16.0f }, const vec3& color = { 1.0f, 1.0f, 1.0f });
		void end();

	private:
		Ref<UI::BoxWidget> m_box;					// The root widget.
		std::vector<UI::Widget*> m_stack;			// This is the widget stack, used during the creation of widgets to aid in forming the widget tree.

		//===== WIDGET STATE =====

		// interaction state
		u64 hoveredID = 0;
		u64 activeID = 0;
		u64 focusedID = 0;
	};

} // MK