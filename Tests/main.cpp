#include <Meka/Meka.hpp>
#include "TestLayer.hpp"

i32 main() {

	MK::AppSpec spec = {};
	spec.Title = "UI-Test";
	spec.Width = 1280;
	spec.Height = 720;

	MK::Application::Init(spec);

	// Load font.
	MK::AssetManager::loadFont("JBM", "assets/fonts/JetBrainsMono-Regular.ttf", 18);

	MK::Application::pushLayer(MakeRef<MK::TestLayer>());

	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}