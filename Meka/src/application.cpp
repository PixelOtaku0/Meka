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
			m_instance->m_renderer = MakeRef<UI::UIRenderer>();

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

				// user defined logic.

				//===> Configure the OpenGL State for normal rendering.
				glEnable(GL_DEPTH_TEST);
				glDepthMask(GL_TRUE);
				glEnable(GL_CULL_FACE);
				glCullFace(GL_BACK);
				glFrontFace(GL_CCW);
				glDisable(GL_BLEND);

				// update the layers
				for (Ref<Layer> layer : m_instance->m_layerStack) {
					layer->OnUpdate(dt);
				}

				// draw ui
				ivec2 dims = Window::getSize();
				UI::UIContext ui;
				UI::UIFrame frame;

				//===> Configure the OpenGL State for UI rendering.
				glDisable(GL_DEPTH_TEST);
				glDisable(GL_CULL_FACE);
				glDepthMask(GL_FALSE);
				glEnable(GL_BLEND);
				glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

				// update the layers
				ui.beginFrame({ 0.0f, 0.0f, (f32)dims.x, (f32)dims.y });
				for (Ref<Layer> layer : m_instance->m_layerStack) {
					layer->OnUIRender(ui);
				}
				ui.endFrame();

				m_instance->m_renderer->draw(ui);

				// swap buffers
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