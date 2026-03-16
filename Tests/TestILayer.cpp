#include "TestLayer.hpp"
#include <model.hpp>

static f32 FPS = 60.0f;

namespace MK {

	static AssetHandle font0 = {};
	static AssetHandle test = {};


	void TestLayer::OnAttach() {

		// get handles.
		font0 = AssetManager::getHandle("font0");
		test = AssetManager::getHandle("test");

		Model model = {};
		model.loadModelData("assets/models/ball.glb");
		model.deleteModelData();

	}
	void TestLayer::OnDetach() {

	}
	void TestLayer::OnUpdate(f32 dt) {

		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

	}
	void TestLayer::OnUIRender(UI::UIContext& ui) {
		
		ivec2 m = Input::GetMousePos();

		AssetHandle fontAtlasHandle = AssetManager::getFont(font0)->getAtlasHandle();


		UI::Widget::Style panelStyle = {};
		panelStyle.color = { 0.5f, 0.4f, 0.3f, 0.6f };
		panelStyle.rounding = 12.0f;
		ui.overlay({ 0.0, 0.0, 640.0f, 640.0f }, panelStyle);
			ui.image({ 4.0f, 4.0f, 256.0f, 256.0f }, fontAtlasHandle);
			ui.text(font0, "0123456789.\nthe quick brown fox jumped over the lazy dog.\nTHE QUICK BROWN FOX JUMPED OVER THE LAZY DOG.", { 8.0f, 264.0f }, {});
		ui.end();

		UI::Widget::Style s = {};
		s.color = { 1.0f, 0.0, 0.0, 1.0 };
		s.rounding = 16.0f;
		ui.quad({ (f32)m.x, (f32)m.y, 64.0f, 64.0f }, s);

	}

} // MK