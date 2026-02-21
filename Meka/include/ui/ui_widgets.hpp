#pragma once

#include "../config.hpp"
#include "../collider.hpp"

namespace MK::UI {

	// Widget Base class
	class Widget {
		friend class UIContext;
	public:

		// Widget types
		enum class Type : u8 {
			TEXT,
			PANEL,
			OVERLAY,

			BOX,
			HBOX,
			VBOX,
		};

		// Widget layout types
		enum class LayoutMode : u8 {
			FLOW,
			ABSOLUTE,
		};

		// Constructor and destructor
		Widget() = default;
		virtual ~Widget() = default;

		// Methods
		virtual void layout(const Rect& r);
		virtual void build(class UIContext& ctx, mat4 proj);

		// Members
		Rect rect = {};
		vec2 uv0 = { 0.0f, 0.0f };
		vec2 uv1 = { 1.0f, 1.0f };
		i32 texID = 0;

		std::vector<Ref<Widget>> children;

		Type type = Type::BOX;
		LayoutMode mode = LayoutMode::FLOW;
	};

	// Widgets

	//===> Panel
	class PanelWidget : public Widget {
	public:
		vec4 color = { 1.0f, 1.0f, 1.0f, 1.0f };

		PanelWidget();
		virtual void build(class UIContext& ctx, mat4 proj) override;
	};

	//====> Box Widget
	class BoxWidget : public Widget {
	public:
		BoxWidget();
	};

	//====> Horizontal Box Widget
	class HBoxWidget : public Widget {
	public:
		HBoxWidget();
		virtual void layout(const Rect& r) override;
	};

	//===> Vertical Box Widget
	class VBoxWidget : public Widget {
	public:
		VBoxWidget();
		virtual void layout(const Rect& r) override;
	};

	//===> Text Widget
	class TextWidget : public Widget {
	public:
		vec4 color = { 1.0f, 1.0f, 1.0f, 1.0f };
		str text = "";
		str fontID = "";

		TextWidget();
		virtual void build(class UIContext& ctx, mat4 proj) override;
	};


} // MK::UI