#include <systems/application.hpp>
#include <systems/projectManager.hpp>
#include <systems/assetManager.hpp>
#include <systems/input.hpp>
#include <systems/physicsManager.hpp>
#include <systems/renderer.hpp>
#include <systems/times.hpp>
#include <systems/log.hpp>
#include <systems/window.hpp>

#include <imgui.h>

namespace mk {

	// ========================================================================================================	//
	//                                               STATIC DATA                                                //
	// ======================================================================================================== //

	namespace {

		// The application's static state
		struct State {

			b8 running = false;						// is the application currently running???
			b8 initialized = false;					// has the application been initialized???
			b8 profilerOpen = false;				// is the profiler open???

			Ref<ImGuiLayer> imGuiLayer = nullptr;	// a pointer to the UI layer
			LayerStack layerStack = {};				// a stack of logic layers

		};

		// Returns the application's static state
		State& state() {
			static State s;
			return s;
		}

		// Is the application initialized???
		bool initialized() {
			return state().initialized;
		}

		// The Meka Event Callback
		void OnEvent(Event& e) {
			if (!initialized()) return;
			auto& s = state();

			// create an event dispatcher
			EventDispatcher dispatcher(e);

			// Handle application termination events
			dispatcher.dispatch<AppTerminateEvent>([&](AppTerminateEvent& e) -> bool {
				s.running = false;
				return true;
			});

			// Mouse scroll is not handled by GLFW's event polling system thus it must be handled here
			dispatcher.dispatch<MouseScrolledEvent>([&](MouseScrolledEvent& e) -> bool {
				Input::SetMouseScroll(e.x, e.y);
				return false;
			});

			// Propagate events down the layer stack
			for (auto it = s.layerStack.end(); it != s.layerStack.begin();) {
				(*--it)->OnEvent(e);
				if (e.isHandled()) {
					break;
				}
			}
		}
	}

	// ========================================================================================================	//
	//                                              APPLICATION STUFF                                           //
	// ======================================================================================================== //

	void Application::Init(path projectPath) {
		if (initialized()) return;
		auto& s = state();

		// Init Subsystems (Order matters!!!)
		Logger::Init(projectPath);
		ProjectManager::Init(projectPath);
		Times::Init();
		Window::Init(800, 600, "Editor", OnEvent);
		Input::Init();
		AssetManager::Init();

		Renderer::Init();
		PhysicsManager::Init();

		// Init and push UI layer
		s.imGuiLayer = MakeRef<ImGuiLayer>();
		pushOverlay(s.imGuiLayer);

		// The Application has been initialized, set the flags
		s.initialized = true;
		s.running = true;

		// Display message
		MK_INFO("Application", "Application initialized!");
	}
	void Application::Run() {
		if (!initialized()) return;
		auto& s = state();

		// Call 'OnAttach()' for all the layers
		for (auto& layer : s.layerStack) layer->OnAttach();

		// Enter mainloop.
		while (s.running) {

			// Update subsystems
			glfwPollEvents();
			Times::Update();
			Input::Update();

			// Call 'OnUpdate(...)' for all the layers
			for (auto& layer : s.layerStack) layer->OnUpdate(Times::getDeltaTime());

			// update the layers
			s.imGuiLayer->Begin();
			for (auto& layer : s.layerStack)
				layer->OnUIRender();

			// toggle profiler window.
			if (Input::IsKeyJustPressed(KEY_F3)) s.profilerOpen = !s.profilerOpen;

			// show profiler overlay.
			if (s.profilerOpen) {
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
				ImVec2 window_pos, window_pos_pivot, window_size;
				window_pos.x = work_pos.x + 4.0f;
				window_pos.y = work_pos.y + 4.0f;
				window_pos_pivot.x = 0.0f;
				window_pos_pivot.y = 0.0f;
				window_size.x = Window::getSize().x - 4.0f;
				window_size.x = Window::getSize().y - 4.0f;
				ImGui::SetNextWindowPos(window_pos, ImGuiCond_Always, window_pos_pivot);
				ImGui::SetNextWindowSize(window_size);
				ImGui::SetNextWindowViewport(viewport->ID);

				ImGui::SetNextWindowBgAlpha(0.6f);
				if (ImGui::Begin("ScopeProfilerWindow", nullptr, window_flags)) {
					f64 _dt = Times::getDeltaTime();
					f64 _dtc = Times::getUnclampedDeltaTime();

					ImGui::Text("Current FPS (CLAMPED)   : %.2f", 1.0 / _dt);
					ImGui::Text("Current FPS (UNCLAMPED) : %.2f", 1.0 / _dtc);

					ImGui::Separator();
					ImGui::Text("Scope Profiles:");

					auto profileIDs = Times::getProfileIDs();
					if (profileIDs) {
						for (const auto& [name, id] : *profileIDs) {
							f64 durationSec = Times::getProfile(id);
							f64 durationMs = durationSec * 1000.0;
							f64 percent = (durationSec / _dtc) * 100.0;

							ImGui::Text("%-48.*s: %.3f ms (%.2f%%)", static_cast<int>(name.size()), name.data(), durationMs, percent);
						}
					}
				}
				ImGui::End();
			}

			s.imGuiLayer->End();

			// swap buffers
			glfwSwapBuffers(Window::GetNative());
			Times::SwapBuffers();
		}
	}
	void Application::Terminate() {
		if (!initialized()) return;
		auto& s = state();

		// Create an application termination event
		Event e = Event::create<AppTerminateEvent>();
		OnEvent(e);
	}
	void Application::Shutdown() {
		if (!initialized()) return;
		auto& s = state();
		s.initialized = false;

		// Clear LayerStack
		s.layerStack.clear();

		// Shutdown Subsystems (Order matters!!!)
		PhysicsManager::Shutdown();
		Renderer::Shutdown();
		AssetManager::Shutdown();
		Input::Shutdown();
		Window::Shutdown();
		Times::Shutdown();
		ProjectManager::Shutdown();
		Logger::Shutdown();

		// Display message
		MK_INFO("Application", "Application terminating!");
	}


	void Application::pushLayer(Ref<Layer> layer) {
		if (!initialized()) return;
		auto& s = state();
		s.layerStack.pushLayer(layer);
	}
	void Application::popLayer(Ref<Layer> layer) {
		if (!initialized()) return;
		auto& s = state();
		s.layerStack.popLayer(layer);
	}
	void Application::pushOverlay(Ref<Layer> layer) {
		if (!initialized()) return;
		auto& s = state();
		s.layerStack.pushOverlay(layer);
	}
	void Application::popOverlay(Ref<Layer> layer) {
		if (!initialized()) return;
		auto& s = state();
		s.layerStack.pushOverlay(layer);
	}

} // mk