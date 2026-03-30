#include "TestLayer.hpp"
#include <model.hpp>

namespace MK {

	void TestLayer::OnAttach() {

		// get handles.
		font0 = AssetManager::getHandle("font0");
		model0 = AssetManager::getHandle("model0");
	}
	void TestLayer::OnDetach() {

	}
	void TestLayer::OnUpdate(f32 dt) {

		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

	}
	void TestLayer::OnUIRender(UI::UIContext& ui) {

		AssetHandle fontAtlasHandle = AssetManager::getFont(font0)->getAtlasHandle();

		UI::Widget::Style panelStyle = {};
		panelStyle.color = { 0.5f, 0.4f, 0.3f, 0.6f };
		panelStyle.rounding = 12.0f;

		ui.overlay({ 0.0, 0.0, 640.0f, 640.0f }, panelStyle);
		ui.text(font0, "FONT ATLAS TEXTURE:", { 8.0f, 8.0f }, {});

		panelStyle.color = { 0.2, 0.15f, 0.1f, 0.6f };
		panelStyle.rounding = 0.0f;
		ui.overlay({ 192.0, 48.0, 256.0f, 256.0f }, panelStyle);
		ui.image({ 0.0f, 0.0f, 256.0f, 256.0f }, fontAtlasHandle);
		ui.end();

		ui.text(font0, "FONT PREVIEW:\n\n0123456789.\nthe quick brown fox jumped over the lazy dog.\nTHE QUICK BROWN FOX JUMPED OVER THE LAZY DOG.", { 8.0f, 312.0f }, {});
		ui.end();

	}

} // MK