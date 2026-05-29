#include <Editor.hpp>
#include <imgui.h>
#include <ImGuizmo.h>
#include <IconsFontAwesome7.h>

namespace MK {

	void SetupImGuiStyle() {

		ImGuiIO& io = ImGui::GetIO(); (void)io;
		f32 baseFontSize = 18.0f;
		f32 iconFontSize = baseFontSize * 2.0f / 3.0f;

		ImFont* font = io.Fonts->AddFontFromFileTTF("assets/fonts/GoogleSansCode-Regular.ttf", baseFontSize);
		IM_ASSERT(font != nullptr);

		static const ImWchar icons_ranges[] = { ICON_MIN_FA, ICON_MAX_16_FA, 0 };
		ImFontConfig icons_config;
		icons_config.MergeMode = true;
		icons_config.PixelSnapH = true;
		icons_config.GlyphMinAdvanceX = iconFontSize;
		io.Fonts->AddFontFromFileTTF(FONT_ICON_FILE_NAME_FAR, iconFontSize, &icons_config, icons_ranges);


		// Enemymouse style by enemymouse from ImThemes
		ImGuiStyle& style = ImGui::GetStyle();

		style.Alpha = 1.0f;
		style.DisabledAlpha = 0.6f;
		style.WindowPadding = ImVec2(8.0f, 8.0f);
		style.WindowRounding = 3.0f;
		style.WindowBorderSize = 1.0f;
		style.WindowMinSize = ImVec2(32.0f, 32.0f);
		style.WindowTitleAlign = ImVec2(0.0f, 0.5f);
		style.WindowMenuButtonPosition = ImGuiDir_Left;
		style.ChildRounding = 3.0f;
		style.ChildBorderSize = 1.0f;
		style.PopupRounding = 0.0f;
		style.PopupBorderSize = 1.0f;
		style.FramePadding = ImVec2(4.0f, 3.0f);
		style.FrameRounding = 3.0f;
		style.FrameBorderSize = 0.0f;
		style.ItemSpacing = ImVec2(8.0f, 4.0f);
		style.ItemInnerSpacing = ImVec2(4.0f, 4.0f);
		style.CellPadding = ImVec2(4.0f, 2.0f);
		style.IndentSpacing = 21.0f;
		style.ColumnsMinSpacing = 6.0f;
		style.ScrollbarSize = 14.0f;
		style.ScrollbarRounding = 9.0f;
		style.GrabMinSize = 20.0f;
		style.GrabRounding = 1.0f;
		style.TabRounding = 4.0f;
		style.TabBorderSize = 0.0f;
		// style.TabMinWidthForCloseButton = 0.0f;
		style.ColorButtonPosition = ImGuiDir_Right;
		style.ButtonTextAlign = ImVec2(0.5f, 0.5f);
		style.SelectableTextAlign = ImVec2(0.0f, 0.0f);

		style.Colors[ImGuiCol_Text] = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
		style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.0f, 0.4f, 0.40784314f, 1.0f);
		style.Colors[ImGuiCol_WindowBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.83f);
		style.Colors[ImGuiCol_ChildBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
		style.Colors[ImGuiCol_PopupBg] = ImVec4(0.15686275f, 0.23921569f, 0.21960784f, 0.6f);
		style.Colors[ImGuiCol_Border] = ImVec4(0.0f, 1.0f, 1.0f, 0.65f);
		style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
		style.Colors[ImGuiCol_FrameBg] = ImVec4(0.4392157f, 0.8f, 0.8f, 0.18f);
		style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.4392157f, 0.8f, 0.8f, 0.27f);
		style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.4392157f, 0.80784315f, 0.85882354f, 0.66f);
		style.Colors[ImGuiCol_TitleBg] = ImVec4(0.13725491f, 0.1764706f, 0.20784314f, 0.73f);
		style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.0f, 1.0f, 1.0f, 0.27f);
		style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.0f, 0.0f, 0.0f, 0.54f);
		style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.2f);
		style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.21960784f, 0.28627452f, 0.29803923f, 0.71f);
		style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.0f, 1.0f, 1.0f, 0.44f);
		style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.0f, 1.0f, 1.0f, 0.74f);
		style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
		style.Colors[ImGuiCol_CheckMark] = ImVec4(0.0f, 1.0f, 1.0f, 0.68f);
		style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.0f, 1.0f, 1.0f, 0.36f);
		style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.0f, 1.0f, 1.0f, 0.76f);
		style.Colors[ImGuiCol_Button] = ImVec4(0.0f, 0.64705884f, 0.64705884f, 0.46f);
		style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.007843138f, 1.0f, 1.0f, 0.43f);
		style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.0f, 1.0f, 1.0f, 0.62f);
		style.Colors[ImGuiCol_Header] = ImVec4(0.0f, 1.0f, 1.0f, 0.33f);
		style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.0f, 1.0f, 1.0f, 0.42f);
		style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.0f, 1.0f, 1.0f, 0.54f);
		style.Colors[ImGuiCol_Separator] = ImVec4(0.0f, 0.49803922f, 0.49803922f, 0.33f);
		style.Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.0f, 0.49803922f, 0.49803922f, 0.47f);
		style.Colors[ImGuiCol_SeparatorActive] = ImVec4(0.0f, 0.69803923f, 0.69803923f, 1.0f);
		style.Colors[ImGuiCol_ResizeGrip] = ImVec4(0.0f, 1.0f, 1.0f, 0.54f);
		style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.0f, 1.0f, 1.0f, 0.74f);
		style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
		style.Colors[ImGuiCol_Tab] = ImVec4(0.1764706f, 0.34901962f, 0.5764706f, 0.862f);
		style.Colors[ImGuiCol_TabHovered] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.8f);
		style.Colors[ImGuiCol_TabActive] = ImVec4(0.19607843f, 0.40784314f, 0.6784314f, 1.0f);
		style.Colors[ImGuiCol_TabUnfocused] = ImVec4(0.06666667f, 0.101960786f, 0.14509805f, 0.9724f);
		style.Colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.13333334f, 0.25882354f, 0.42352942f, 1.0f);
		style.Colors[ImGuiCol_PlotLines] = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
		style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
		style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
		style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
		style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(0.1882353f, 0.1882353f, 0.2f, 1.0f);
		style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(0.30980393f, 0.30980393f, 0.34901962f, 1.0f);
		style.Colors[ImGuiCol_TableBorderLight] = ImVec4(0.22745098f, 0.22745098f, 0.24705882f, 1.0f);
		style.Colors[ImGuiCol_TableRowBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
		style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.0f, 1.0f, 1.0f, 0.06f);
		style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.0f, 1.0f, 1.0f, 0.22f);
		style.Colors[ImGuiCol_DragDropTarget] = ImVec4(1.0f, 1.0f, 0.0f, 0.9f);
		style.Colors[ImGuiCol_NavHighlight] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 1.0f);
		style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.0f, 1.0f, 1.0f, 0.7f);
		style.Colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.8f, 0.8f, 0.8f, 0.2f);
		style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.039215688f, 0.09803922f, 0.08627451f, 0.51f);

		// Set Gizmo style
		ImGuizmo::Style& gizmo_style = ImGuizmo::GetStyle();

		gizmo_style.TranslationLineThickness = 4.5f;
		gizmo_style.TranslationLineArrowSize = 7.5f;
		gizmo_style.RotationLineThickness = 3.0f;
		gizmo_style.RotationOuterLineThickness = 1.0f;
		gizmo_style.ScaleLineThickness = 4.5f;
		gizmo_style.ScaleLineCircleSize = 7.5f;
		gizmo_style.HatchedAxisLineThickness = 6.0f;
		gizmo_style.CenterCircleSize = 6.0f;

		gizmo_style.Colors[ImGuizmo::COLOR::DIRECTION_X] = ImVec4(0.729f, 0.290f, 0.290f, 1.0f);
		gizmo_style.Colors[ImGuizmo::COLOR::DIRECTION_Y] = ImVec4(0.247f, 0.557f, 0.259f, 1.0f);
		gizmo_style.Colors[ImGuizmo::COLOR::DIRECTION_Z] = ImVec4(0.243f, 0.545f, 0.600f, 1.0f);
		gizmo_style.Colors[ImGuizmo::COLOR::PLANE_X] = ImVec4(0.729f, 0.290f, 0.290f, 0.6f);
		gizmo_style.Colors[ImGuizmo::COLOR::PLANE_Y] = ImVec4(0.247f, 0.557f, 0.259f, 0.6f);
		gizmo_style.Colors[ImGuizmo::COLOR::PLANE_Z] = ImVec4(0.243f, 0.545f, 0.600f, 0.6f);
		gizmo_style.Colors[ImGuizmo::COLOR::TEXT] = ImVec4(0.9019608f, 0.8862745f, 0.8745098f, 1.0f);
	}

	Editor::Editor()
		: m_sceneHierarcgyPanel(&m_context), m_propertiesPanel(&m_context), m_viewport(&m_context), m_contentBrowserPanel(&m_context) {}

	void Editor::OnAttach() {

		// Set the theme
		SetupImGuiStyle();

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
		tc.orientation = quat(glm::radians(vec3(45.0f, 0.0f, 135.0f)));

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
				m_context.alt = (Input::IsKeyPressed(KEY_LEFT_ALT) || Input::IsKeyPressed(KEY_LEFT_ALT));
				m_context.ctrl = (Input::IsKeyPressed(KEY_LEFT_CTRL) || Input::IsKeyPressed(KEY_LEFT_CTRL));
				m_context.shft = (Input::IsKeyPressed(KEY_LEFT_SHIFT) || Input::IsKeyPressed(KEY_LEFT_SHIFT));

				// shortcuts
				if (!e.repeat) {
					switch (e.key) {
					case KEY_R:
						if (m_context.focused == Panel::Viewport)
							if ((m_context.gizmoMode & Gizmo::Rotate) == 0) {
								m_context.gizmoMode = Gizmo::Rotate;
								m_context.gizmoIsLocal = false;
							}
							else if (!m_context.gizmoIsLocal) {
								m_context.gizmoIsLocal = true;
							}
							else {
								m_context.gizmoMode = Gizmo::None;
							}
						break;
					case KEY_G:
						if (m_context.focused == Panel::Viewport)
							if ((m_context.gizmoMode & Gizmo::Translate) == 0) {
								m_context.gizmoMode = Gizmo::Translate;
								m_context.gizmoIsLocal = false;
							}
							else if (!m_context.gizmoIsLocal) {
								m_context.gizmoIsLocal = true;
							}
							else {
								m_context.gizmoMode = Gizmo::None;
							}
						break;
					case KEY_S:
						if (m_context.focused == Panel::Viewport)
							if ((m_context.gizmoMode & Gizmo::Scale) == 0) {
								m_context.gizmoMode = Gizmo::Scale;
								m_context.gizmoIsLocal = false;
							}
							else if (!m_context.gizmoIsLocal) {
								m_context.gizmoIsLocal = true;
							}
							else {
								m_context.gizmoMode = Gizmo::None;
							}
						break;

					case KEY_X:
						if (m_context.focused == Panel::Viewport)
							if (m_context.gizmoMode & Gizmo::Rotate) m_context.gizmoMode = (Gizmo)(((m_context.gizmoMode & Gizmo::Rotate) == Gizmo::Rotate) ? Gizmo::RotateX : Gizmo::Rotate);
							else if (m_context.gizmoMode & Gizmo::Translate) m_context.gizmoMode = (Gizmo)(((m_context.gizmoMode & Gizmo::Translate) == Gizmo::Translate) ? Gizmo::TranslateX : Gizmo::Translate);
							else if (m_context.gizmoMode & Gizmo::Scale) m_context.gizmoMode = (Gizmo)(((m_context.gizmoMode & Gizmo::Scale) == Gizmo::Scale) ? Gizmo::ScaleX : Gizmo::Scale);
						break;
					case KEY_Y:
						if (m_context.focused == Panel::Viewport)
							if (m_context.gizmoMode & Gizmo::Rotate) m_context.gizmoMode = (Gizmo)(((m_context.gizmoMode & Gizmo::Rotate) == Gizmo::Rotate) ? Gizmo::RotateZ : Gizmo::Rotate);
							else if (m_context.gizmoMode & Gizmo::Translate) m_context.gizmoMode = (Gizmo)(((m_context.gizmoMode & Gizmo::Translate) == Gizmo::Translate) ? Gizmo::TranslateY : Gizmo::Translate);
							else if (m_context.gizmoMode & Gizmo::Scale) m_context.gizmoMode = (Gizmo)(((m_context.gizmoMode & Gizmo::Scale) == Gizmo::Scale) ? Gizmo::ScaleZ : Gizmo::Scale);
						break;
					case KEY_Z:
						if (m_context.focused == Panel::Viewport)
							if (m_context.gizmoMode & Gizmo::Rotate) m_context.gizmoMode = (Gizmo)(((m_context.gizmoMode & Gizmo::Rotate) == Gizmo::Rotate) ? Gizmo::RotateZ : Gizmo::Rotate);
							else if (m_context.gizmoMode & Gizmo::Translate) m_context.gizmoMode = (Gizmo)(((m_context.gizmoMode & Gizmo::Translate) == Gizmo::Translate) ? Gizmo::TranslateZ : Gizmo::Translate);
							else if (m_context.gizmoMode & Gizmo::Scale) m_context.gizmoMode = (Gizmo)(((m_context.gizmoMode & Gizmo::Scale) == Gizmo::Scale) ? Gizmo::ScaleZ : Gizmo::Scale);
						break;

					case KEY_F:
						if (m_camController.getCamMode() == EditorCamController::CamMode::ORBIT) {
							if (m_context.selectedEntity) m_camController.setPivot(m_context.selectedEntity.GetComponent<TransformComponent>().position);
							else m_camController.setPivot({ 0.0f, 0.0f, 0.0f });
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
			Renderer::submit(static_cast<u32>(id), meshComponent.handle, transformComponent, Entity(id, m_context.scene.get()) == m_context.selectedEntity);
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
					if (ImGui::MenuItem("new", "ctrl+n"));
					if (ImGui::MenuItem("open", "ctrl+o"));
					if (ImGui::MenuItem("save", "ctrl+s"));
					if (ImGui::MenuItem("save as", "ctrl+chift+s"));
					if (ImGui::MenuItem("close", "ctrl+q")) Application::Terminate();
					ImGui::EndMenu();
				}
				ImGui::EndMenuBar();
			}

			// Draw the panels
			m_sceneHierarcgyPanel.draw();
			m_propertiesPanel.draw();
			m_viewport.draw(m_camController);
			m_contentBrowserPanel.draw();

			if (ImGui::Begin("Debug")) {
				ImGui::Text("Current Hovered Window: %d", static_cast<i32>(m_context.focused));
				ImGui::Text("Current Gizmo Mode: %d", static_cast<u32>(m_context.gizmoMode));

				ivec2 size = m_viewport.getSize();
				ImGui::Text("Viewport Size: [%u, %u]", size.x, size.y);

				ivec2 min = m_viewport.getMinBound();
				ImGui::Text("MinBound: [%u, %u]", min.x, min.y);

				ivec2 max = m_viewport.getMaxBound();
				ImGui::Text("%s MaxBound: [%u, %u]", ICON_FA_CIRCLE_USER, max.x, max.y);

				vec2 mpos = Input::GetMousePos();
				ImGui::Text("MousePos: [%f, %f]", mpos.x, mpos.y);

			}
			ImGui::End();

		}
		ImGui::PopStyleVar(2);
		ImGui::End();

	}

} // MK