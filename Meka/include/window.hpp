#pragma once

#include "config.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace MK {
	
	// The Window Abstraction Layer
	class Window {
	public:

		static void Init();														// Initialize Window singleton
		static void Shutdown();													// Shutdown Window singleton

		static bool Setup(i32 width, i32 height, const char* title);			// Set up the window

		static void setViewport(i32 width, i32 height);
		static void resetViewport();

		static ivec2 getSize();

		static GLFWwindow* GetNative();											// Get the GLFWwindow*

	private:
		Window() = default;
		static Window* m_instance;

		// GLFW Window Handle
		GLFWwindow* m_window = nullptr;

		// Other
		ivec2 m_size = { 1, 1 };
	};

} // MK