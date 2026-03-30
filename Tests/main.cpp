#include <Meka/Meka.hpp>
#include "TestLayer.hpp"

#define __DEBUG__

i32 main() {

	MK::AppSpec spec = {};
	spec.Title = "UI-Test";
	spec.Width = 640;
	spec.Height = 640;

	std::cout << "Init\n";
	MK::Application::Init(spec);

	// Load font.
	MK::FontLoadConfig loadConfig = {};
	loadConfig.fontPath = "assets/fonts/JetBrainsMono-Regular.ttf";
	loadConfig.fontSize = 18;
	MK::AssetManager::loadFont("font0", loadConfig);

	// Load Model
	MK::AssetManager::loadModel("model0", { "assets/models/cube.glb" });


	MK::Application::pushLayer(MakeRef<MK::TestLayer>());
	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}