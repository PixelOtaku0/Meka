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

	bool Window::Setup(i32 width, i32 height, const char* title) {
		if (m_instance != nullptr) {

			// Initialize GLFW
			glfwInit();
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