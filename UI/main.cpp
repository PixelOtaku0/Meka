#include <Meka/Meka.hpp>
#include "UILayer.hpp"

i32 main() {

	MK::AppSpec spec = {};
	spec.Title = "UI-Test";
	spec.Width = 1280;
	spec.Height = 720;

	MK::Application::Init(spec);

	// Load font.
	MK::AssetManager::loadFont("JBM", "assets/fonts/JetBrainsMono-Regular.ttf", 48);

	MK::Application::pushLayer(MakeRef<MK::UILayer>());

	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}