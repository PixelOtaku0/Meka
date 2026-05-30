#pragma once

#include "config.hpp"
#include "times.hpp"
#include "event.hpp"
#include "window.hpp"
#include "input.hpp"
#include "layer.hpp"
#include "ImGuiLayer.hpp"
#include "assets.hpp"

namespace MK {

	// The application specification
	struct AppSpec {
		i32 Width = 1280;
		i32 Height = 720;
		const char* Title = "No Name";
		path ProjectPath = "assets";	// TODO: make a proper project system.
	};


	// The application class.
	class Application {
	public:
		static void Init(AppSpec& spec);
		static void Run();
		static void Terminate();
		static void Shutdown();

		// Layers
		static void pushLayer(Ref<Layer> layer);										// Add a layer to the top of the layerStack.
		static void popLayer(Ref<Layer> layer);											// Pop a layer from the top of the layerStack.
		static void pushOverlay(Ref<Layer> layer);										// Add an overlay to the top of the layerStack.
		static void popOverlay(Ref<Layer> layer);										// Pop an overlay from the top of the layerStack.

		static path getProjectPath();

	private:
		void OnEvent(Event& e);

	private:
		Application() = default;
		static Application* m_instance;
		std::filesystem::path m_projectPath = {};										// The root directory.

	private:
		bool m_running = false;
		bool m_profilerOpen = false;
		LayerStack m_layerStack;

		Ref<ImGuiLayer> m_imGuiLayer = nullptr;
		Ref<UI::UIRenderer> m_renderer = nullptr;
	};

	// Create an application


} // MK