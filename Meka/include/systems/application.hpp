#pragma once

#include <core.hpp>
#include <layer.hpp>
#include <ImGuiLayer.hpp>

namespace mk {

	// The application class
	class Application {
	public:

		static void Init(path projectPath);				// Initialize the application
		static void Run();								// Run the application's mainloop
		static void Terminate();						// Create an application termination event
		static void Shutdown();							// Shutdown application

		static void pushLayer(Ref<Layer> layer);		// Add a layer to the top of the layerStack.
		static void popLayer(Ref<Layer> layer);			// Pop a layer from the top of the layerStack.
		static void pushOverlay(Ref<Layer> layer);		// Add an overlay to the top of the layerStack.
		static void popOverlay(Ref<Layer> layer);		// Pop an overlay from the top of the layerStack.

	};

} // mk