#include <systems/window.hpp>
#include <systems/projectManager.hpp>
#include <utils.hpp>

namespace mk {

	// ========================================================================================================	//
	//                                               STATIC DATA                                                //
	// ======================================================================================================== //

	namespace {

		// The window's static state
		struct State {

			b8 initialized = false;					// has the application been initialized???

			EventCallback eventCallback = nullptr;	// a pointer to the Meka EventCallback (in the Application)
			GLFWwindow* window = nullptr;			// a pointer to the window provided by GLFW

			ivec2 windowSize = { 1, 1 };			// the size of the window
			ivec2 viewportSize = { 1, 1 };			// the size of the viewport

		};

		// Returns the window's static state
		State& state() {
			static State s;
			return s;
		}

		// Is the window initialized???
		bool initialized() {
			return state().initialized;
		}

		// The OpenGL Error Callback
		static void APIENTRY OnGLDebug(GLenum source, GLenum type, u32 id, GLenum severity, GLsizei length, const char* msg, const void* userParam) {
			MK_ERROR("Window", "{}: {}", id, msg);
		}
	}

	// ========================================================================================================	//
	//                                               WINDOW STUFF                                               //
	// ======================================================================================================== //


	void Window::Init(EventCallback eventCallback) {
		if (initialized()) return;
		auto& s = state();
		s.initialized = true;

		// Initialize GLFW
		glfwInit();

		// Get the window settings from the project manager
		ProjectSettings::WindowSettings& settings = ProjectManager::getSettings().window;

#ifdef __DEBUG__
		glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);
#endif

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

		// Create GLFW window
		s.window = glfwCreateWindow(settings.width, settings.height, settings.title.c_str(), NULL, NULL);
		if (!s.window) {
			glfwTerminate();
			MK_ASSERT(0, "Window", "Failed to create GLFW window");
		}

		// Set the context
		glfwMakeContextCurrent(s.window);

		// Initialize the GLAD GL loader
		if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
			MK_ASSERT(0, "Window", "Failed to initialize GLAD");
		}

		// enable error output
#ifdef __DEBUG__
		glEnable(GL_DEBUG_OUTPUT);
		glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
		glDebugMessageCallback(OnGLDebug, nullptr);
		glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
#endif

		// Set viewport
		s.windowSize = { settings.width, settings.height };
		glViewport(0, 0, settings.width, settings.height);
		glfwSwapInterval(settings.vsync);

		// this is for textures a bit later. TODO: dig deeper into this
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

		// setup callbacks
		s.eventCallback = eventCallback;
		glfwSetWindowUserPointer(s.window, &s);

		glfwSetWindowCloseCallback(s.window, [](GLFWwindow* window) -> void {
			State& s = *(State*)glfwGetWindowUserPointer(window);
			Event e = Event::create<WindowCloseEvent>();
			s.eventCallback(e);

		});
		glfwSetWindowSizeCallback(s.window, [](GLFWwindow* window, i32 width, i32 height) {
			State& s = *(State*)glfwGetWindowUserPointer(window);

			s.windowSize.x = width;
			s.windowSize.y = height;
			glViewport(0, 0, width, height);

			Event e = Event::create<WindowResizeEvent>(width, height);
			s.eventCallback(e);

		});
		glfwSetKeyCallback(s.window, [](GLFWwindow* window, i32 key, i32 scancode, i32 action, i32 mods) {
			State& s = *(State*)glfwGetWindowUserPointer(window);

			Event e = {};

			switch (action) {
			case GLFW_PRESS:	e = Event::create<KeyPressedEvent>(key, false);		break;
			case GLFW_REPEAT:	e = Event::create<KeyPressedEvent>(key, true);		break;
			case GLFW_RELEASE:	e = Event::create<KeyReleasedEvent>(key);			break;
			default: break;
			}
			s.eventCallback(e);

		});
		glfwSetCharCallback(s.window, [](GLFWwindow* window, u32 key) {
			State& s = *(State*)glfwGetWindowUserPointer(window);
			Event e = Event::create<KeyTypedEvent>(key);
			s.eventCallback(e);

		});
		glfwSetMouseButtonCallback(s.window, [](GLFWwindow* window, i32 button, i32 action, i32 mods) {
			State& s = *(State*)glfwGetWindowUserPointer(window);

			Event e = {};

			switch (action) {
			case GLFW_PRESS:	e = Event::create<MouseButtonPressedEvent>(button);	break;
			case GLFW_RELEASE:	e = Event::create<MouseButtonReleasedEvent>(button);break;
			default: break;
			}
			s.eventCallback(e);

		});
		glfwSetCursorPosCallback(s.window, [](GLFWwindow* window, f64 xpos, f64 ypos) {
			State& s = *(State*)glfwGetWindowUserPointer(window);
			Event e = Event::create<MouseMovedEvent>(static_cast<i32>(xpos), static_cast<i32>(ypos));
			s.eventCallback(e);

		});
		glfwSetScrollCallback(s.window, [](GLFWwindow* window, f64 xoffset, f64 yoffset) {
			State& s = *(State*)glfwGetWindowUserPointer(window);
			Event e = Event::create<MouseScrolledEvent>(static_cast<i32>(xoffset), static_cast<i32>(yoffset));
			s.eventCallback(e);

		});
	}

	void Window::Shutdown() {
		if (!initialized()) return;
		auto& s = state();
		s.initialized = false;

		// Destroy the window
		glfwDestroyWindow(s.window);
		glfwTerminate();
		s.window = nullptr;
	}


	void Window::setViewport(i32 width, i32 height) {
		if (!initialized()) return;
		auto& s = state();

		s.viewportSize = { width, height };
		glViewport(0, 0, s.viewportSize.x, s.viewportSize.y);
	}
	void Window::resetViewport() {
		if (!initialized()) return;
		auto& s = state();

		s.viewportSize = s.windowSize;
		glViewport(0, 0, s.viewportSize.x, s.viewportSize.y);
	}

	ivec2 Window::getSize() {
		if (!initialized()) return {};
		auto& s = state();
		return s.windowSize;
	}
	ivec2 Window::getViewportSize() {
		if (!initialized()) return {};
		auto& s = state();
		return s.viewportSize;
	}

	GLFWwindow* Window::GetNative() {
		if (!initialized()) return nullptr;
		auto& s = state();
		return s.window;
	}

} // mk