#include "UILayer.hpp"

namespace MK {


	void UILayer::OnAttach() {

	}
	void UILayer::OnDetach() {

	}
	void UILayer::OnUpdate(f32 dt) {

		UI::UIContext ui;
		UI::UIFrame frame;

		ui.beginFrame({ -1.0f, -1.0f, 2.0f, 2.0f });

		ui.hbox();
			ui.panel({ 1.0f, 0.0f, 0.0f });
			ui.end();
			ui.panel({ 0.0f, 1.0f, 0.0f });
			ui.end();
			ui.panel({ 0.0f, 0.0f, 1.0f });
			ui.end();
		ui.end();

		ui.endFrame(frame);
		m_renderer.draw(frame);
	}

} // MK