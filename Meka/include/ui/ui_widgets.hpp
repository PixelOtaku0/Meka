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

			PANEL,
			OVERLAY,

			BOX,
			HBOX,
			VBOX,

		};

		// Constructor and destructor
		Widget() = default;
		virtual ~Widget() = default;

		// Methods
		virtual void layout(const Rect& r);
		virtual void build(class UIFrame& frame);

		// Members
		Rect rect = {};
		std::vector<Ref<Widget>> children;
		Type type;
		bool is_flowing = true;
	};

	// Widgets

	//===> Panel
	class PanelWidget : public Widget {
	public:
		vec3 color = { 0.0f, 0.0f, 0.0f };
		PanelWidget();
		virtual void build(class UIFrame& frame) override;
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


} // MK::UI