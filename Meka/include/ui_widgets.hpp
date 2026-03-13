#pragma once

#include "config.hpp"
#include "collider.hpp"
#include "assets.hpp"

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

		// Style information
		struct Style {
			vec4 color = vec4(1.0f);
			f32 rounding = 8.0f;

			Style() = default;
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
		
		Type type = Type::BOX;
		LayoutMode mode = LayoutMode::FLOW;
		
		Style style;

		std::vector<Ref<Widget>> children;

	};

	// Widgets

	//===> Panel
	class PanelWidget : public Widget {
	public:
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
		str text = "";
		AssetHandle fontID;

		TextWidget();
		virtual void build(class UIContext& ctx, mat4 proj) override;
	};


} // MK::UI