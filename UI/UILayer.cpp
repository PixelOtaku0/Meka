#include "UILayer.hpp"

static f32 frame = 0.0f;

namespace MK {


	void UILayer::OnAttach() {

	}
	void UILayer::OnDetach() {

	}
	void UILayer::OnUpdate(f32 dt) {

		frame += 0.1 * dt;

		Rect r = { 0.5f, 0.0f, 1.0f, 1.0f };
		r.pos.y = frame;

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
			ui.overlay(r, {0.5f, 0.6f, 0.7f});
			ui.end();
		ui.end();

		ui.endFrame(frame);
		m_renderer.draw(frame);
	}

} // MK