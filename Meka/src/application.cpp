#include <application.hpp>


static struct MemStats {

	bool initialized = false;
	u64 usage = 0;

	void Init() { initialized = true; }
	void Shutdown() { initialized = false; }

} memStats;

void* operator new(size_t size) {
	if (memStats.initialized) {
		memStats.usage += size;
	}
	return malloc(size);
}

void operator delete(void* ptr, size_t size) {
	if (memStats.initialized) {
		memStats.usage -= size;
	}
	free(ptr);
}

namespace MK {

	Application* Application::m_instance = nullptr;

	void Application::Init(AppSpec& spec) {
		if (m_instance == nullptr) {

			//====> Create Application Instance
			m_instance = new Application();

			//====> Init Subsystems
			memStats.Init();										// init memStats
			Times::Init();											// init Times

			Window::Init();											// init Window
			Window::Setup(spec.Width, spec.Height, spec.Title);
			Window::SetEventCallback(std::bind(&Application::OnEvent, m_instance, std::placeholders::_1));

			Input::Init();											// init Input
			AssetManager::Init();									// init AssetManager

			// Init UIRenderer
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

			// user defined logic.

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

			// draw ui
			ivec2 dims = Window::getSize();
			UI::UIContext ui;

			//===> Configure the OpenGL State for UI rendering.
			glDisable(GL_DEPTH_TEST);
			glDisable(GL_CULL_FACE);
			glDepthMask(GL_FALSE);
			glEnable(GL_BLEND);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

			// update the layers
			ui.beginFrame({ 0.0f, 0.0f, (f32)dims.x, (f32)dims.y });
			for (auto& layer : m_instance->m_layerStack) layer->OnUIRender(ui);
			ui.endFrame();

			m_instance->m_renderer->draw(ui);

			// swap buffers
			glfwSwapBuffers(Window::GetNative());
		}
	}


	void Application::Terminate() {
		if (m_instance == nullptr) return;
		Event e = Event::create<AppTerminateEvent>();
		m_instance->OnEvent(e);
	}

	void Application::Shutdown() {
		if (m_instance == nullptr) return;

		//====> Clear LayerStack
		m_instance->m_layerStack.clear();

		//====> Shutdown Subsystems
		AssetManager::Shutdown();					// shutdown asset manager
		Input::Shutdown();							// shutdown input
		Window::Shutdown();							// shutdown window
		Times::Shutdown();							// shutdown times
		memStats.Shutdown();						// shutdown memStats

		//====> Delete Application Instance	
		delete m_instance;
		m_instance = nullptr;

		if (memStats.usage > 0) {
			std::cout << "You have a " << memStats.usage << " byte(s) memory leak!!\n";
		}
		else {
			std::cout << "All memory successfully freed!!\n";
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
		dispatcher.dispatch<AppTerminateEvent>([&](AppTerminateEvent& e) -> bool {
			m_instance->m_running = false;
			return true;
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