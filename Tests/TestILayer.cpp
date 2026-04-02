#include "TestLayer.hpp"

namespace MK {

	void TestLayer::OnAttach() {

		// get handles.
		font0 = AssetManager::getHandle("font0");
		model0 = AssetManager::getHandle("model0");

		// Create Frame Buffer
		FrameBufferCreateConfig fboCreateConfig = {};
		fboCreateConfig.width = 256;
		fboCreateConfig.height = 256;
		fboCreateConfig.depthAttachment = TextureFormat::D24S8;
		fboCreateConfig.colorAttachments = { TextureFormat::RGBA };

		fbo.setData(fboCreateConfig);
	}
	void TestLayer::OnDetach() {
		fbo.del();
	}
	void TestLayer::OnUpdate(f32 dt) {

		fbo.bind();
		Window::setViewport(fbo.getWidth(), fbo.getHeight());

		glClearColor(0.5f, 0.1f, 0.9f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		fbo.unbind();
		Window::resetViewport();

	}
	void TestLayer::OnUIRender(UI::UIContext& ui) {

		AssetHandle fontAtlasHandle = AssetManager::getFont(font0)->getAtlasHandle();

		UI::Widget::Style panelStyle = {};
		panelStyle.color = { 0.5f, 0.4f, 0.3f, 0.6f };
		panelStyle.rounding = 0.0f;

		ui.overlay({ 0.0, 0.0, 640.0f, 640.0f }, panelStyle);

		panelStyle.color = { 0.2, 0.15f, 0.1f, 0.6f };
		ui.overlay({ 192.0, 48.0, 256.0f, 256.0f }, panelStyle);
			ui.texture({ 0.0f, 0.0f, 256.0f, 256.0f }, fbo.getColorAttachmentID(0));
		ui.end();

		ui.end();

	}

} // MK