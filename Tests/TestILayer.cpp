#include "TestLayer.hpp"

static f32 FPS = 60.0f;

namespace MK {


	void TestLayer::OnAttach() {

		auto ft = AssetManager::getFont("JBM");

		std::cout << "lineHeight: " << ft->getLineHeight() << std::endl;

	}
	void TestLayer::OnDetach() {

	}
	void TestLayer::OnUpdate(f32 dt) {

		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		FPS = (dt == 0.0f) ? 60.0f : 1.0 / dt;

	}
	void TestLayer::OnUIRender(UI::UIContext& ui) {

		vec2 mpos = Input::GetMousePos();
		ui.quad({ 16.0f, 16.0f, 512.0f, 512.0f }, { 0.5f, 0.4f, 0.3f, 1.0f });
		ui.text("JBM", "Hello World", { mpos.x, mpos.y }, { 0.1f, 0.3f, 0.5f, 1.0f });

	}

} // MK