#include <application.hpp>

namespace MK {

	Application* Application::m_instance = nullptr;

	void Application::Init(AppSpec& spec) {
		if (m_instance == nullptr) {

			//====> Create Application Instance
			m_instance = new Application();

			//====> Initialize Subsystems

			// set some data
			m_instance->m_cwd = std::filesystem::current_path();
			m_instance->m_root = (spec.RootDir.empty()) ? m_instance->m_cwd : spec.RootDir;

			// init window.
			Window::Init();
			Window::Setup(spec.Width, spec.Height, spec.Title);

			// init input
			Input::Init();

			// init asset manager
			AssetManager::Init();
		}
	}

	void Application::Run() {
		if (m_instance) {
			while (!glfwWindowShouldClose(Window::GetNative())) {

				// update the input
				Input::Update();

				// calculate the delta time
				f32 currentTime = glfwGetTime();
				f32 dt = currentTime - m_instance->m_lastFrameTime;
				m_instance->m_lastFrameTime = currentTime;

				// update the layers
				for (Ref<Layer> layer : m_instance->m_layerStack) {
					layer->OnUpdate(dt);
				}

				glfwSwapBuffers(Window::GetNative());
			}
		}
	}

	void Application::Shutdown() {
		if (m_instance) {

			//====> Clear LayerStack
			m_instance->m_layerStack.clear();

			//====> Shutdown Subsystems
			AssetManager::Shutdown();
			Input::Shutdown();
			Window::Shutdown();

			//====> Delete Application Instance	
			delete m_instance;
			m_instance = nullptr;
		}
	}



	// FileSystem
	std::filesystem::path Application::getRootDir() {
		if (m_instance) {
			return m_instance->m_root;
		}
		return {};
	}
	std::filesystem::path Application::getCWD() {
		if (m_instance) {
			return m_instance->m_cwd;
		}
		return {};
	}



	// Layers
	void Application::pushLayer(Ref<Layer> layer) {
		if (m_instance) {
			m_instance->m_layerStack.pushLayer(layer);
		}
	}
	void Application::popLayer(Ref<Layer> layer) {
		if (m_instance) {
			m_instance->m_layerStack.popLayer(layer);
		}
	}
	void Application::pushOverlay(Ref<Layer> layer) {
		if (m_instance) {
			m_instance->m_layerStack.pushOverlay(layer);
		}
	}
	void Application::popOverlay(Ref<Layer> layer) {
		if (m_instance) {
			m_instance->m_layerStack.pushOverlay(layer);
		}
	}

} // MK