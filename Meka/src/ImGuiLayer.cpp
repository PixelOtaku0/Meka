#include <ImGuiLayer.hpp>

#include <glad/glad.h>
#include <window.hpp>

#define IMGUI_IMPL_OPENGL_LOADER_GLAD
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <ImGuizmo.h>

namespace MK {

	ImGuiLayer::ImGuiLayer() {

		// Setup Dear ImGui context
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO(); (void)io;
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
		io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // Enable Docking
		io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;       // Enable Multi-Viewport / Platform Windows

		// When viewports are enabled we tweak WindowRounding/WindowBg so platform windows can look identical to regular ones.
		ImGuiStyle& style = ImGui::GetStyle();
		if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
			style.WindowRounding = 0.0f;
			style.Colors[ImGuiCol_WindowBg].w = 1.0f;
		}

		// Setup Platform/Renderer backends
		std::stringstream RendererBackendVersion;
		RendererBackendVersion << "#version 430 core";
		ImGui_ImplGlfw_InitForOpenGL(Window::GetNative(), true);
		ImGui_ImplOpenGL3_Init(RendererBackendVersion.str().c_str());

	}
	ImGuiLayer::~ImGuiLayer() {

	}

	void ImGuiLayer::OnAttach() {

	}
	void ImGuiLayer::OnDetach() {
		
		// Cleanup
		ImGui_ImplOpenGL3_Shutdown();
		ImGui_ImplGlfw_Shutdown();
		ImGui::DestroyContext();
	}
	void ImGuiLayer::OnEvent(Event& e) {

		// Consume Events
		// ImGuiIO& io = ImGui::GetIO(); (void)io;
		// e. |= e.IsInCategory(EventCategoryMouse) & io.WantCaptureMouse;
		// e. |= e.IsInCategory(EventCategoryKeyBoard) & io.WantCaptureKeyboard;
	}
	void ImGuiLayer::OnUpdate(f32 dt) {

	}
	void ImGuiLayer::OnUIRender() {

	}

	void ImGuiLayer::Begin() {

		ImGuiIO& io = ImGui::GetIO(); (void)io;

		// Start the Dear ImGui frame
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();
		ImGuizmo::BeginFrame();
	}
	void ImGuiLayer::End() {

		ImGuiIO& io = ImGui::GetIO(); (void)io;
		ivec2 Dims = Window::getSize();
		io.DisplaySize = ImVec2(Dims.x, Dims.y);

		// Rendering
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
			GLFWwindow* backup_current_context = glfwGetCurrentContext();
			ImGui::UpdatePlatformWindows();
			ImGui::RenderPlatformWindowsDefault();
			glfwMakeContextCurrent(backup_current_context);
		}
	}

} // MK