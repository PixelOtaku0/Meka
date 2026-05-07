#include <Editor.hpp>
#include <imgui.h>

namespace MK {


	Editor::Editor() : m_sceneHierarcgyPanel(m_selectedEntity) {}

	void Editor::OnAttach() {

		// Create empty scene
		m_scene = MakeRef<Scene>();

		Entity e = m_scene->creatEntity();
		e.GetComponent<TagComponent>().tag = "model0";
		e.AddComponent<TransformComponent>();
		e.AddComponent<MeshComponent>(AssetManager::getHandle("model0"));

		// set the context
		m_sceneHierarcgyPanel.setContext(m_scene);

		// Create Frame Buffer
		FrameBufferCreateConfig frameBufferCreateConfig = {};
		frameBufferCreateConfig.width = 1;
		frameBufferCreateConfig.height = 1;
		frameBufferCreateConfig.depthAttachment = TextureFormat::D24S8;
		frameBufferCreateConfig.colorAttachments = { TextureFormat::RGBA };
		m_viewportFrameBuffer.setData(frameBufferCreateConfig);

		// Configure Editor Camera Controller
		m_camController.init(1, 1);

	}
	void Editor::OnDetach() {

	}
	void Editor::OnEvent(Event& e) {

		// Terminate application
		EventDispatcher dispatcher(e);
		dispatcher.dispatch<WindowCloseEvent>([](WindowCloseEvent& e) -> bool {
			Application::Terminate();
			return false;
		});
	}
	void Editor::OnUpdate(f32 dt) {
		ProfileScope();

		m_camController.update(m_scene, dt);

		// Clear default frame buffer attachments.
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		// Bind frame buffer.
		m_viewportFrameBuffer.bind();
		Window::setViewport(m_viewportSize.x, m_viewportSize.y);

		// Clear viewport framebuffer.
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// draw stuff
		RenderScene env = {};
		env.viewPos = m_camController.getPos();
		env.view = m_camController.getView();
		env.proj = m_camController.getProj();

		Renderer::begin(env);
		for (auto [id, transformComponent, meshComponent] : m_scene->get().view<TransformComponent, MeshComponent>().each()) {
			Renderer::submit(meshComponent.handle, transformComponent);
		}
		Renderer::end();

		// Unbind frame buffer.
		m_viewportFrameBuffer.unbind();
		Window::resetViewport();

	}
	void Editor::OnUIRender() {
		ProfileScope();

		// ImGui::ShowDemoWindow();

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

			// 1. Viewport
			ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
			if (ImGui::Begin("Viewport")) {

				// if the view port window size is not the same as the framebuffer size, resize frame buffer.
				ImVec2 viewportWindowSize = ImGui::GetContentRegionAvail();
				if ((m_viewportSize.x != viewportWindowSize.x || m_viewportSize.y != viewportWindowSize.y) && viewportWindowSize.x > 0.0f && viewportWindowSize.y > 0.0f) {

					m_viewportSize.x = viewportWindowSize.x;
					m_viewportSize.y = viewportWindowSize.y;

					m_viewportFrameBuffer.resize(m_viewportSize.x, m_viewportSize.y);
					m_camController.updateAspect(m_scene, (f32)m_viewportSize.x / (f32)m_viewportSize.y);
				}

				// draw framebuuffer image onto the viewport.
				ImGui::Image(
					m_viewportFrameBuffer.getColorAttachmentID(0),
					ImVec2(m_viewportSize.x, m_viewportSize.y),
					ImVec2(0, 1),
					ImVec2(1, 0)
				);
			}
			ImGui::PopStyleVar();
			ImGui::End();

			// 2. Other
			ImGui::Begin("Properties"); ImGui::End();

			m_sceneHierarcgyPanel.draw();

			ImGui::Begin("AssetManager"); ImGui::End();
			if (ImGui::Begin("Debug")) {

			}
			ImGui::End();

		}
		ImGui::PopStyleVar(2);
		ImGui::End();

	}

} // MK