#include <Editor.hpp>
#include <imgui.h>

namespace MK {

	void Editor::OnAttach() {

		m_model0 = AssetManager::getHandle("model0");

		ShaderCreateConfig cfg = {};
		cfg.vertSrc = R"(
			#version 430 core

			layout (location = 0) in vec3 aPos;
			layout (location = 1) in vec3 aNorm;
			layout (location = 2) in vec2 aUV;

			uniform mat4 u_View;
			uniform mat4 u_Proj;
			uniform mat4 u_Model;

			void main() {
				gl_Position = u_Proj * u_View * u_Model * vec4(aPos, 1.0);
			}
		)";
		cfg.fragSrc = R"(
			#version 430 core

			layout (location = 0) out vec4 fragCol;

			void main() {
				fragCol = vec4(0.7, 0.8, 0.6, 1.0);
			}
		)";

		m_shader0 = AssetManager::makeShader("shader0", cfg);

		// Create empty scene
		m_scene = MakeRef<Scene>();

		// Create Frame Buffer
		FrameBufferCreateConfig frameBufferCreateConfig = {};
		frameBufferCreateConfig.width = 640;
		frameBufferCreateConfig.height = 360;
		frameBufferCreateConfig.depthAttachment = TextureFormat::D24S8;
		frameBufferCreateConfig.colorAttachments = { TextureFormat::RGBA };
		m_viewportFrameBuffer.setData(frameBufferCreateConfig);

		// Configure Editor Camera Controller
		m_camController.init(1280, 720);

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

		m_camController.update(m_scene, dt);

		// Clear default frame buffer attachments.
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Bind frame buffer.
		m_viewportFrameBuffer.bind();
		Window::setViewport(640, 360);

		// Clear frame buffer attachments.
		glClearColor(0.1f, 0.2f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// draw stuff

		Ref<Shader> shader = AssetManager::getShader(m_shader0);
		shader->bind();
		shader->SetMat4("u_View", m_camController.getView());
		shader->SetMat4("u_Proj", m_camController.getProj());
		shader->SetMat4("u_Model", mat4(1.0f));

		Ref<Model> model = AssetManager::getModel(m_model0);
		for (auto& mesh : model->meshes) {
			mesh.vao.bind();
			mesh.vbo.bind();
			mesh.ibo.bind();
			glDrawElements(GL_TRIANGLES, mesh.indices.size(), GL_UNSIGNED_INT, (void*)0);
			mesh.vao.unbind();
		}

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
					ImVec2(1280, 720),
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