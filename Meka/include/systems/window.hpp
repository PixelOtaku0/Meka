#pragma once

#include <core.hpp>
#include <event.hpp>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace mk {
	
	// The Window Abstraction Layer
	class Window {
	public:

		static void Init();														// Initialize Window singleton
		static void Shutdown();													// Shutdown Window singleton

		static bool Setup(i32 width, i32 height, const char* title);			// Set up the window
		static void SetEventCallback(std::function<void(Event&)> eventCallback);

		static void setViewport(i32 width, i32 height);
		static void resetViewport();

		static ivec2 getSize();
		static ivec2 getViewportSize();

		static GLFWwindow* GetNative();											// Get the GLFWwindow*

	private:
		Window() = default;
		static Window* m_instance;
		std::function<void(Event&)> m_eventCallback = nullptr;

		// GLFW Window Handle
		GLFWwindow* m_window = nullptr;

		// Other
		ivec2 m_windowSize = { 1, 1 };
		ivec2 m_viewportSize = { 1, 1 };
	};

} // mk