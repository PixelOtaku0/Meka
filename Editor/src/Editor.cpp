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

		vec2 scroll = Input::GetMouseScroll();
		if (scroll.x + scroll.y != 0.0f) std::cout << "\033[32mscrollX: " << scroll.x << ", scrollY: " << scroll.y << "\033[0m\n";

		// Unbind frame buffer.
		m_viewportFrameBuffer.unbind();
		Window::resetViewport();

	}
	void Editor::OnUIRender() {
		ProfileScope();

		const ImGuiViewport* viewport = ImGui::GetMainViewport();
		ImGui::SetNextWindowPos(viewport->WorkPos);
		ImGui::SetNextWindowSize(viewport->WorkSize);
		ImGui::SetNextWindowViewport(viewport->ID);

		ImGuiWindowFlags window_flags = 0;
		window_flags |= ImGuiWindowFlags_MenuBar;
		window_flags |= ImGuiWindowFlags_NoDocking;
		window_flags |= ImGuiWindowFlags_NoTitleBar;
		window_flags |= ImGuiWindowFlags_NoCollapse;
		window_flags |= ImGuiWindowFlags_NoResize;
		window_flags |= ImGuiWindowFlags_NoMove;
		window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus;
		window_flags |= ImGuiWindowFlags_NoNavFocus;

		ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
		if (ImGui::Begin("FullScreenWindow", (bool*)0, window_flags)) {

			// Submit the DockSpace
			ImGuiIO& io = ImGui::GetIO();
			if (io.ConfigFlags & ImGuiConfigFlags_DockingEnable) {
				ImGuiID dockspace_id = ImGui::GetID("MainEditorDockSpace");
				ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_None);
			}

			// Content goes here

			// 1. Viewport
			if (ImGui::Begin("Viewport")) {
				ImGui::Image(
					m_viewportFrameBuffer.getColorAttachmentID(0),
					ImVec2(),
					ImVec2(0, 1),
					ImVec2(1, 0)
				);
			}
			ImGui::End();

		}
		ImGui::PopStyleVar(2);
		ImGui::End();

	}

} // MK