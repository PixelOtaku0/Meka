#include <Application.hpp>

#include <iostream>

namespace MK {

	Application* Application::m_instance = nullptr;

	void Application::Init(AppSpec& spec) {
		if (m_instance == nullptr) {

			//====> Create Application Instance
			m_instance = new Application();

			//====> Initialize Subsystems

			// init window.
			Window::Init();
			Window::Setup(spec.Width, spec.Height, spec.Title);

			// init input
			Input::Init();
		}
	}

	void Application::Run() {
		if (m_instance) {
			while (!glfwWindowShouldClose(Window::GetNative())) {

				// update the input
				Input::Update();

				// clear screen
				glClearColor(0.1, 0.15, 0.2, 1.0f);
				glClear(GL_COLOR_BUFFER_BIT);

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
			Input::Shutdown();
			Window::Shutdown();

			//====> Delete Application Instance	
			delete m_instance;
			m_instance = nullptr;
		}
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