#include <Editor.hpp>
#include <imgui.h>

namespace MK {

	void Editor::OnAttach() {

		// Create Frame Buffer
		FrameBufferCreateConfig frameBufferCreateConfig = {};
		frameBufferCreateConfig.width = 640;
		frameBufferCreateConfig.height = 360;
		frameBufferCreateConfig.depthAttachment = TextureFormat::D24S8;
		frameBufferCreateConfig.colorAttachments = { TextureFormat::RGBA };
		m_viewportFrameBuffer.setData(frameBufferCreateConfig);

	}
	void Editor::OnDetach() {

	}
	void Editor::OnEvent(Event& e) {
		EventDispatcher dispatcher(e);
		dispatcher.dispatch<WindowCloseEvent>([](WindowCloseEvent& e) -> bool {
			Application::Terminate();
			return false;
		});
	}
	void Editor::OnUpdate(f32 dt) {
		ProfileScope();

		// Clear default frame buffer attachments.
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Bind frame buffer.
		m_viewportFrameBuffer.bind();
		Window::setViewport(640, 360);

		// Clear frame buffer attachments.
		glClearColor(0.1f, 0.2f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Unbind frame buffer.
		m_viewportFrameBuffer.unbind();
		Window::resetViewport();

	}
	void Editor::OnUIRender() {
		ProfileScope();

		ImGui::ShowMetricsWindow();

		if (ImGui::Begin("Viewport")) {
			ImGui::Image(
				m_viewportFrameBuffer.getColorAttachmentID(0),
				ImVec2(640, 360),
				ImVec2(0, 1),
				ImVec2(1, 0)
			);
		}
		ImGui::End();
	}

} // MK