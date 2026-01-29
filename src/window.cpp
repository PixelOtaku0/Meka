#include <window.hpp>

#define __DEBUG__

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

		// Ignore non-significant error/warning codes
		if (id == 131169 || id == 131185 || id == 131218 || id == 131204) return;

		// print error to the terminal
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
			glViewport(0, 0, width, height);

			// setup callbacks
			// ...

			return true;

		}
		return false;
	}

	GLFWwindow* Window::GetNative() {
		if (m_instance) {
			return m_instance->m_window;
		}
		return nullptr;
	}

} // MK