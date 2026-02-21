#include "UILayer.hpp"

static f32 FPS = 60.0f;

namespace MK {


	void UILayer::OnAttach() {

	}
	void UILayer::OnDetach() {

	}
	void UILayer::OnUpdate(f32 dt) {

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_DST_ALPHA);
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		FPS = (dt == 0.0f) ? 60.0f : 1.0 / dt;

	}
	void UILayer::OnUIRender(UI::UIContext& ui) {

		ui.text("JBM", "Current FPS = " + std::to_string(FPS), { 16.0f, 16.0f }, { 0.1f, 0.3f, 0.5f, 1.0f });

		ui.image({ 120.0f, 120.0f, 540.0f, 540.0f });

	}

} // MK