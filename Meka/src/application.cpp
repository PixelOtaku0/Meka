#include <application.hpp>
#include <renderer.hpp>
#include <imgui.h>

namespace MK {

	Application* Application::m_instance = nullptr;

	void Application::Init(AppSpec& spec) {
		if (m_instance == nullptr) {

			//====> Create Application Instance
			m_instance = new Application();

			//====> Init Subsystems
			Times::Init();
			Window::Init();
			Window::Setup(spec.Width, spec.Height, spec.Title);
			Window::SetEventCallback(std::bind(&Application::OnEvent, m_instance, std::placeholders::_1));
			Input::Init();
			AssetManager::Init();
			AssetManager::Scan(spec.ProjectPath);
			Renderer::Init();

			m_instance->m_projectPath = spec.ProjectPath;
			m_instance->m_imGuiLayer = MakeRef<ImGuiLayer>();
			pushOverlay(m_instance->m_imGuiLayer);
			m_instance->m_renderer = MakeRef<UI::UIRenderer>();
		}
	}

	void Application::Run() {
		if (m_instance == nullptr) return;

		// Call all the layers' 'OnAttach' methods
		for (auto& layer : m_instance->m_layerStack) layer->OnAttach();

		// Enter mainloop.
		m_instance->m_running = true;
		while (m_instance->m_running) {

			// Update subsystems
			Times::Update();
			Input::Update();

			//===> Configure the OpenGL State for normal rendering.
			glEnable(GL_DEPTH_TEST);
			glDepthFunc(GL_LEQUAL);
			glDepthMask(GL_TRUE);
			glEnable(GL_CULL_FACE);
			glCullFace(GL_BACK);
			glFrontFace(GL_CCW);
			glDisable(GL_BLEND);

			// update the layers
			for (auto& layer : m_instance->m_layerStack) layer->OnUpdate(Times::getDeltaTime());

			// update the layers
			m_instance->m_imGuiLayer->Begin();
			for (auto& layer : m_instance->m_layerStack) layer->OnUIRender();

			// toggle profiler window.
			if (Input::IsKeyJustPressed(KEY_F3)) m_instance->m_profilerOpen = !m_instance->m_profilerOpen;

			// show profiler overlay.
			if (m_instance->m_profilerOpen) {
				ImGuiIO& io = ImGui::GetIO();

				ImGuiWindowFlags window_flags = 0;
				window_flags |= ImGuiWindowFlags_NoMove;
				window_flags |= ImGuiWindowFlags_NoDecoration;
				window_flags |= ImGuiWindowFlags_NoDocking;
				window_flags |= ImGuiWindowFlags_AlwaysAutoResize;
				window_flags |= ImGuiWindowFlags_NoSavedSettings;
				window_flags |= ImGuiWindowFlags_NoFocusOnAppearing;
				window_flags |= ImGuiWindowFlags_NoNav;

				const ImGuiViewport* viewport = ImGui::GetMainViewport();
				ImVec2 work_pos = viewport->WorkPos;
				ImVec2 work_size = viewport->WorkSize;
				ImVec2 window_pos, window_pos_pivot;
				window_pos.x = work_pos.x + 8.0f;
				window_pos.y = work_pos.y + 8.0f;
				window_pos_pivot.x = 0.0f;
				window_pos_pivot.y = 0.0f;
				ImGui::SetNextWindowPos(window_pos, ImGuiCond_Always, window_pos_pivot);
				ImGui::SetNextWindowViewport(viewport->ID);

				ImGui::SetNextWindowBgAlpha(0.6f);
				if (ImGui::Begin("ScopeProfilerWindow", (bool*)0, window_flags)) {
					ImGui::Text("Current FPS: %f", 1.0f / Times::getDeltaTime());

					ImGui::Separator();
					ImGui::Text("Scope Profiles:");
					for (auto& [k, v] : Times::getProfileIDs()) {
						ImGui::Text("%-48s: %f ms", k.c_str(), Times::getProfile(v) * 1000.0);
					}
				}
				ImGui::End();
			}

			
			m_instance->m_imGuiLayer->End();
			
			// swap buffers
			glfwSwapBuffers(Window::GetNative());
			Times::SwapBuffers();
		}
	}


	void Application::Terminate() {
		if (m_instance == nullptr) return;
		Event e = Event::create<AppTerminateEvent>();
		m_instance->OnEvent(e);
	}

	void Application::Shutdown() {
		if (m_instance == nullptr) return;

		//====> Shutdown Subsystems
		Renderer::Shutdown();						// shutdown renderer
		AssetManager::Shutdown();					// shutdown asset manager
		Input::Shutdown();							// shutdown input
		Window::Shutdown();							// shutdown window
		Times::Shutdown();							// shutdown times

		std::cout << "Subsystems have been shut down\n";
		std::cout << "ImGui Layer ref count: " << m_instance->m_imGuiLayer.use_count() << std::endl;
		
		//====> Clear LayerStack
		m_instance->m_layerStack.clear();
		std::cout << "Layer stack cleared\n";

		std::cout << "ImGui Layer ref count: " << m_instance->m_imGuiLayer.use_count() << std::endl;

		//====> Delete Application Instance	
		delete m_instance;
		m_instance = nullptr;

		if (m_instance == nullptr) std::cout << "Deleted application\n";
	}


	// FileSystem
	path Application::getProjectPath() {
		if (m_instance == nullptr) return "";
		return m_instance->m_projectPath;
	}

	
	// Layers
	void Application::pushLayer(Ref<Layer> layer) {
		if (m_instance == nullptr) return;
		m_instance->m_layerStack.pushLayer(layer);
	}
	void Application::popLayer(Ref<Layer> layer) {
		if (m_instance == nullptr) return;
		m_instance->m_layerStack.popLayer(layer);
	}
	void Application::pushOverlay(Ref<Layer> layer) {
		if (m_instance == nullptr) return;
		m_instance->m_layerStack.pushOverlay(layer);
	}
	void Application::popOverlay(Ref<Layer> layer) {
		if (m_instance == nullptr) return;
		m_instance->m_layerStack.pushOverlay(layer);
	}


	// OnEvent
	void Application::OnEvent(Event& e) {
		if (m_instance == nullptr) return;

		// Handle 'Application' related events
		EventDispatcher dispatcher(e);

		// Handle application termination events
		dispatcher.dispatch<AppTerminateEvent>([&](AppTerminateEvent& e) -> bool {
			std::cout << "Application terminating\n";
			m_instance->m_running = false;
			return true;
		});

		// Mouse scroll is not handled by GLFW's event polling system thus it must be handled here
		dispatcher.dispatch<MouseScrolledEvent>([&](MouseScrolledEvent& e) -> bool {
			Input::SetMouseScroll(e.x, e.y);
			return false;
		});

		// Propagate events down the layer stack
		for (auto it = m_layerStack.end(); it != m_layerStack.begin();) {
			(*--it)->OnEvent(e);
			if (e.isHandled()) {
				break;
			}
		}

	}

} // MK