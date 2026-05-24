#include <Editor.hpp>
#include <imgui.h>

namespace MK {


	Editor::Editor() : m_sceneHierarcgyPanel(&m_context), m_propertiesPanel(&m_context), m_viewport(&m_context) {}

	void Editor::OnAttach() {

		// Create empty scene
		m_context.scene = MakeRef<Scene>();

		Entity e0 = m_context.scene->creatEntity();
		e0.GetComponent<TagComponent>().tag = "plane";
		e0.AddComponent<MeshComponent>(AssetManager::getHandle("model0"));

		Entity e1 = m_context.scene->creatEntity();
		e1.GetComponent<TagComponent>().tag = "ball";
		e1.AddComponent<MeshComponent>(AssetManager::getHandle("model1"));

		Entity e2 = m_context.scene->creatEntity();
		e2.GetComponent<TagComponent>().tag = "light";

		auto& tc = e2.GetComponent<TransformComponent>();
		tc.position = { 0.0f, 10.0f, 0.0f };
		tc.orientation = quat(1.0f, 0.0f, 0.0f, 0.0f);

		auto& lc = e2.AddComponent<LightComponent>();
		lc.ambient = vec4(1.0f, 1.0f, 1.0f, 1.0f);
		lc.diffuse = vec4(1.0f, 1.0f, 1.0f, 1.0f);
		lc.specular = vec4(1.0f, 1.0f, 1.0f, 1.0f);




		Entity e3 = m_context.scene->creatEntity();
		e3.GetComponent<TagComponent>().tag = "ball";
		e3.AddComponent<MeshComponent>(AssetManager::getHandle("model1"));


		Entity e4 = m_context.scene->creatEntity();
		e4.GetComponent<TagComponent>().tag = "ball";
		e4.AddComponent<MeshComponent>(AssetManager::getHandle("model1"));

		// Configure Editor Camera Controller
		m_camController.init(1, 1);

	}
	void Editor::OnDetach() {

	}
	void Editor::OnEvent(Event& e) {
		EventDispatcher dispatcher(e);

		// Terminate application
		dispatcher.dispatch<WindowCloseEvent>(
			[](WindowCloseEvent& e) -> bool {
				Application::Terminate();
				return false;
			}
		);

		// Handle shortcuts
		dispatcher.dispatch<KeyPressedEvent>(
			[&](KeyPressedEvent& e) -> bool {

				// command keys.
				m_context.ctrl = (Input::IsKeyPressed(KEY_LEFT_CTRL) || Input::IsKeyPressed(KEY_LEFT_CTRL));
				m_context.shft = (Input::IsKeyPressed(KEY_LEFT_SHIFT) || Input::IsKeyPressed(KEY_LEFT_SHIFT));

				// shortcuts
				if (!e.repeat) {
					switch (e.key) {
					case KEY_R:
						if (m_context.focused == Panel::Viewport)
							m_context.gizmoMode = (m_context.gizmoMode & Gizmo::Rotate) ? Gizmo::None : Gizmo::Rotate;
						break;
					case KEY_G:
						if (m_context.focused == Panel::Viewport)
							m_context.gizmoMode = (m_context.gizmoMode & Gizmo::Translate) ? Gizmo::None : Gizmo::Translate;
						break;
					case KEY_S:
						if (m_context.focused == Panel::Viewport)
							m_context.gizmoMode = (m_context.gizmoMode & Gizmo::Scale) ? Gizmo::None : Gizmo::Scale;
						break;

					case KEY_F:
						if (m_camController.getCamMode() == EditorCamController::CamMode::ORBIT) {
							if (m_context.selectedEntity) m_camController.setPivot(m_context.selectedEntity.GetComponent<TransformComponent>().position);
							else m_camController.setPivot({0.0f, 0.0f, 0.0f});
						}
						break;

					default:
						break;
					}
				}

				return false;
			}
		);
	}
	void Editor::OnUpdate(f32 dt) {
		ProfileScope();

		m_camController.update(m_context.scene, dt);

		// Clear default frame buffer attachments.
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		// Bind frame buffer.
		m_viewport.bind();
		ivec2 size = m_viewport.getSize();
		Window::setViewport(size.x, size.y);

		// Clear viewport framebuffer.
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		GLuint v = UINT32_MAX;
		glClearTexImage(m_viewport.getFrameBuffer().getColorAttachmentID(1), 0, GL_RED_INTEGER, GL_UNSIGNED_INT, &v);

		// draw stuff
		RenderScene env = {};
		env.viewPos = m_camController.getPos();
		env.view = m_camController.getView();
		env.proj = m_camController.getProj();

		for (auto [id, transformComponent, lightComponent] : m_context.scene->get().view<TransformComponent, LightComponent>().each()) {

			// update light vector based on it's type (POINT or DIRECTIONAL).
			lightComponent.lightVector = (lightComponent.lightVector.w == 0.0f) ?
				vec4(vec3(0.0f, 1.0f, 0.0f) * transformComponent.orientation, 0.0f) :
				vec4(transformComponent.position, 1.0f);
			env.lights.push_back(lightComponent);
		}

		Renderer::begin(env);
		for (auto [id, transformComponent, meshComponent] : m_context.scene->get().view<TransformComponent, MeshComponent>().each()) {
			Renderer::submit(static_cast<u32>(id), meshComponent.handle, transformComponent);
		}
		Renderer::end();

		// Unbind frame buffer.
		m_viewport.unbind();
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

			// Draw a menubar
			if (ImGui::BeginMenuBar()) {

				// 'file' menu
				if (ImGui::BeginMenu("file")) {
					if (ImGui::MenuItem("new", "ctrl+n", false, true));
					if (ImGui::MenuItem("open", "ctrl+o", false, true));
					if (ImGui::MenuItem("save", "ctrl+s", false, true));
					if (ImGui::MenuItem("save as", "ctrl+chift+s", false, true));
					if (ImGui::MenuItem("close", "ctrl+q", false, true)) Application::Terminate();
					ImGui::EndMenu();
				}
				ImGui::EndMenuBar();
			}

			// Draw the panels
			m_sceneHierarcgyPanel.draw();
			m_propertiesPanel.draw();
			m_viewport.draw(m_camController);

			ImGui::Begin("AssetManager"); ImGui::End();
			if (ImGui::Begin("Debug")) {
				ImGui::Text("Current Hovered Window: %d", static_cast<i32>(m_context.focused));
				ImGui::Text("Current Gizmo Mode: %d", static_cast<u32>(m_context.gizmoMode));

				ivec2 size = m_viewport.getSize();
				ImGui::Text("Viewport Size: [%u, %u]", size.x, size.y);

				ivec2 min = m_viewport.getMinBound();
				ImGui::Text("MinBound: [%u, %u]", min.x, min.y);

				ivec2 max = m_viewport.getMaxBound();
				ImGui::Text("MaxBound: [%u, %u]", max.x, max.y);

				vec2 mpos = Input::GetMousePos();
				ImGui::Text("MousePos: [%f, %f]", mpos.x, mpos.y);

			}
			ImGui::End();

		}
		ImGui::PopStyleVar(2);
		ImGui::End();

	}

} // MK