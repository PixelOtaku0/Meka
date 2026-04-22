#pragma once

#include "config.hpp"
#include "assets.hpp"
#include "ui_widgets.hpp"

namespace MK::UI {

	// Constants
	constexpr u64 maxUIQuadCnt = 512;					// Will change this a bit later.
	constexpr u64 maxUIVertCnt = 2048;					// maxUIQuadCnt * 4
	constexpr u64 maxUIIndexCnt = 3072;					// maxUIQuadCnt * 6

	// A point in a 2D space
	struct UIVert {
		std::array<f32, 2> position = { 0.0f, 0.0f };
		std::array<f32, 2> texcoord = { 0.0f, 0.0f };
		std::array<f32, 4> color = { 0.0f, 0.0f, 0.0f, 0.0f };
		std::array<f32, 4> rect = { 0.0f, 0.0f, 0.0f, 0.0f };
		f32 texIndex = 0.0f;
		f32 rounding = 0.0f;
	};

	// All the geometry data for a frame.
	struct UIFrame {
		u32 quadCnt = 0;
		u32 vertCnt = 0;
		u32 indexCnt = 0;
		u32 texCnt = 0;

		std::array<UIVert, maxUIVertCnt> vertices;
		std::array<u32, maxUIIndexCnt> indices;
		std::array<u32, 16> textures = { 0 };

		UIFrame();
		bool addTexture(u32 texID);
	};

	// A structure to be used to define the UI per frame.
	class UIContext {
		friend class Widget;
		friend class PanelWidget;
		friend class TextWidget;
		friend class UIRenderer;
	public:
		UIContext();

		void beginFrame(const Rect& rect);
		void endFrame();

		bool vbox();
		bool hbox();
		bool panel(const Widget::Style& style = {});
		bool quad(const Rect& rect = {}, const Widget::Style& style = {});
		bool overlay(const Rect& rect = {}, const Widget::Style& style = {});
		bool text(AssetHandle fontHandle, const str& Text, const vec2& pos, const Widget::Style& style = {});
		bool image(const Rect& rect = {}, AssetHandle texHandle = {}, const vec2& uv0 = {0.0f, 0.0f}, const vec2& uv1 = {1.0f, 1.0f}, const Widget::Style& style = {});
		bool texture(const Rect& rect = {}, u32 texID = {}, const vec2& uv0 = { 0.0f, 0.0f }, const vec2& uv1 = { 1.0f, 1.0f }, const Widget::Style& style = {});
		bool button(const Rect& rect = {}, const Widget::Style& style = {});
		void end();

	private:
		mat4 m_proj = mat4(1.0f);
		Ref<BoxWidget> m_box;														// The root widget.
		std::vector<UIFrame> frames;												// The frame batches.
		std::vector<std::function<void(UIContext&)>> overlayDrawCmds;				// Commands to draw the overlay.
		std::vector<Widget*> m_stack;												// This is the widget stack, used during the creation of widgets to aid in forming the widget tree.
	};

} // MK