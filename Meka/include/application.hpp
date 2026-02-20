#pragma once

#include "window.hpp"
#include "input.hpp"
#include "layer.hpp"
#include "assets.hpp"

namespace MK {

	// The application specification
	struct AppSpec {
		i32 Width = 1280;
		i32 Height = 720;
		const char* Title = "No Name";
		std::filesystem::path RootDir = {};
	};


	// The application class.
	class Application {
	public:
		static void Init(AppSpec& spec);
		static void Run();
		static void Shutdown();

		// Layers
		static void pushLayer(Ref<Layer> layer);										// Add a layer to the top of the layerStack.
		static void popLayer(Ref<Layer> layer);											// Pop a layer from the top of the layerStack.

		static void pushOverlay(Ref<Layer> layer);										// Add an overlay to the top of the layerStack.
		static void popOverlay(Ref<Layer> layer);										// Pop an overlay from the top of the layerStack.

		static std::filesystem::path getRootDir();										// get the directory that the application will use for relative paths.
		static std::filesystem::path getCWD();											// get the current working directory, or the directory the application was excecuted from.

	private:
		Application() = default;
		static Application* m_instance;

		std::filesystem::path m_root = {};												// The root directory.
		std::filesystem::path m_cwd = {};												// The application excecution path.
		f32 m_lastFrameTime = 0.0f;														// to be used for calculating the delta time between frames.

	private:
		LayerStack m_layerStack;
		Ref<UI::UIRenderer> m_renderer = nullptr;
	};

	// Create an application


} // MK