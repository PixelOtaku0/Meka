#pragma once

#include <core.hpp>
#include <event.hpp>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace mk {

	// forward declaration
	class Application;

	// A function that takes an mk::Event& as a parameter and returns void
	using EventCallback = void(*)(Event&);
	
	// The Window Abstraction Layer
	class Window {
		friend class Application;
	public:
		static void setViewport(i32 width, i32 height);
		static void resetViewport();

		static ivec2 getSize();
		static ivec2 getViewportSize();

		static GLFWwindow* GetNative();

	private:
		static void Init(i32 width, i32 height, const char* title, EventCallback eventCallback);
		static void Shutdown();
	};

} // mk