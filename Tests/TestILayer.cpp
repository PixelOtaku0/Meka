#include "TestLayer.hpp"

static f32 FPS = 60.0f;

namespace MK {


	void TestLayer::OnAttach() {

		auto ft = AssetManager::getFont("JBM");

	}
	void TestLayer::OnDetach() {

	}
	void TestLayer::OnUpdate(f32 dt) {

		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

	}
	void TestLayer::OnUIRender(UI::UIContext& ui) {

		vec2 mpos = Input::GetMousePos();
		UI::Widget::Style s = {};
		s.color = { 1.0f, 0.0, 0.0, 1.0 };
		s.rounding = 12.0f;
		ui.quad({ mpos.x, mpos.y, 512.0f, 512.0f }, s);

	}

} // MK