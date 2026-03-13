#include "TestLayer.hpp"

static f32 FPS = 60.0f;

namespace MK {

	static AssetHandle font0 = {};


	void TestLayer::OnAttach() {

		// get font handle.
		font0 = AssetManager::getHandle("font0");

	}
	void TestLayer::OnDetach() {

	}
	void TestLayer::OnUpdate(f32 dt) {

		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

	}
	void TestLayer::OnUIRender(UI::UIContext& ui) {

		// configure widget style.
		UI::Widget::Style s = {};
		s.color = { 1.0f, 0.0, 0.0, 1.0 };
		s.rounding = 12.0f;

		// draw a quad in the mouse position.
		vec2 mpos = Input::GetMousePos();
		ui.quad({ mpos.x, mpos.y, 512.0f, 512.0f }, s);

		// draw text on topleft
		ui.text(font0, "Hello World", { 4.0f, 4.0f }, {});

	}

} // MK