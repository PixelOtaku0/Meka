#include <window.hpp>

namespace MK {

	// Initialize the global window instance.
	Window* Window::m_instance = nullptr;


	void Window::Init() {
		if (m_instance == nullptr) {
			m_instance = new Window();
		}
	}

	void Window::Shutdown() {
		if (m_instance != nullptr) {
			glfwDestroyWindow(m_instance->m_window);
			glfwTerminate();

			// delete singleton instance
			delete m_instance;
			m_instance = nullptr;
		}
	}


	// The error display callback.
	static void APIENTRY glDebugOutput(GLenum source, GLenum type, u32 id, GLenum severity, GLsizei length, const char* msg, const void* userParam) {
		std::cout << "[\033[31merr " << id << "\033[0m]: " << msg << std::endl;
	}

	bool Window::Setup(i32 width, i32 height, const char* title) {
		if (m_instance != nullptr) {

			// Initialize GLFW
			glfwInit();
			glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);
			glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
			glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
			glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
			glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

			// Create GLFW window
			m_instance->m_window = glfwCreateWindow(width, height, title, NULL, NULL);
			if (!m_instance->m_window) {
				std::cout << "Failed to create GLFW window" << std::endl;
				glfwTerminate();
				return false;
			}

			// Set the context
			glfwMakeContextCurrent(m_instance->m_window);

			// Initialize the GLAD GL loader
			if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
				std::cout << "Failed to initialize GLAD" << std::endl;
				return EXIT_FAILURE;
			}

			// enable error output
#ifdef __DEBUG__
			glEnable(GL_DEBUG_OUTPUT);
			glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
			glDebugMessageCallback(glDebugOutput, nullptr);
			glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
#endif

			// Set viewport
			m_instance->m_size = { width, height };
			glViewport(0, 0, width, height);
			glfwSwapInterval(0);

			// this is for textures a bit later
			glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

			// setup callbacks
			glfwSetWindowUserPointer(m_instance->m_window, m_instance);

			glfwSetWindowCloseCallback(m_instance->m_window, [](GLFWwindow* window) -> void {
				Window& data = *(Window*)glfwGetWindowUserPointer(window);
				Event e = Event::create<WindowCloseEvent>();
				data.m_eventCallback(e);
			});
			glfwSetWindowSizeCallback(m_instance->m_window, [](GLFWwindow* window, i32 width, i32 height) {
				Window& data = *(Window*)glfwGetWindowUserPointer(window);

				data.m_size.x = width;
				data.m_size.y = height;
				glViewport(0, 0, width, height);

				Event e = Event::create<WindowResizeEvent>(width, height);
				data.m_eventCallback(e);
			});
			glfwSetKeyCallback(m_instance->m_window, [](GLFWwindow* window, i32 key, i32 scancode, i32 action, i32 mods) {
				Window& data = *(Window*)glfwGetWindowUserPointer(window);

				Event e = {};
				
				switch (action) {
				case GLFW_PRESS:
					e = Event::create<KeyPressedEvent>(key, false);
					data.m_eventCallback(e);
					break;
				
				case GLFW_REPEAT:
					e = Event::create<KeyPressedEvent>(key, true);
					data.m_eventCallback(e);
					break;

				case GLFW_RELEASE:
					e = Event::create<KeyReleasedEvent>(key);
					data.m_eventCallback(e);
					break;

				default:
					break;
				}
			});
			glfwSetCharCallback(m_instance->m_window, [](GLFWwindow* window, u32 key) {
				Window& data = *(Window*)glfwGetWindowUserPointer(window);
				Event e = Event::create<KeyTypedEvent>(key);
				data.m_eventCallback(e);
			});
			glfwSetMouseButtonCallback(m_instance->m_window, [](GLFWwindow* window, i32 button, i32 action, i32 mods) {
				Window& data = *(Window*)glfwGetWindowUserPointer(window);

				Event e = {};

				switch (action) {
				case GLFW_PRESS:
					e = Event::create<MouseButtonPressedEvent>(button);
					data.m_eventCallback(e);
					break;

				case GLFW_RELEASE:
					e = Event::create < MouseButtonReleasedEvent > (button);
					data.m_eventCallback(e);
					break;

				default:
					break;
				}
			});
			glfwSetCursorPosCallback(m_instance->m_window, [](GLFWwindow* window, f64 xpos, f64 ypos) {
				Window& data = *(Window*)glfwGetWindowUserPointer(window);
				Event e = Event::create<MouseMovedEvent>(xpos, ypos);
				data.m_eventCallback(e);
			});
			glfwSetScrollCallback(m_instance->m_window, [](GLFWwindow* window, f64 xoffset, f64 yoffset) {
				Window& data = *(Window*)glfwGetWindowUserPointer(window);
				Event e = Event::create<MouseScrolledEvent>(xoffset, yoffset);
				data.m_eventCallback(e);
			});

			return true;

		}
		return false;
	}


	void Window::SetEventCallback(std::function<void(Event&)> eventCallback) {
		if (m_instance) {
			m_instance->m_eventCallback = eventCallback;
		}
	}

	void Window::setViewport(i32 width, i32 height) {
		if (!m_instance) return;
		glViewport(0, 0, width, height);
	}
	void Window::resetViewport() {
		if (!m_instance) return;
		glViewport(0, 0, m_instance->m_size.x, m_instance->m_size.y);
	}

	ivec2 Window::getSize() {
		if (m_instance) {
			return m_instance->m_size;
		}
		return {};
	}

	GLFWwindow* Window::GetNative() {
		if (m_instance) {
			return m_instance->m_window;
		}
		return nullptr;
	}

} // MK