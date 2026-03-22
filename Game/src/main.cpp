#include <Game.hpp>

// enable debug mode
#define __DEBUG__


int main() {

	// Application Specification.
	MK::AppSpec spec;
	spec.Width = 1280;
	spec.Height = 720;
	spec.Title = "Gun-Gala";
	spec.RootDir = "C:\\Dev\\Meka";

	// Init Application
	MK::Application::Init(spec);

	// Load Assets
	MK::FontLoadConfig fontLoadConfig = {};
	fontLoadConfig.fontPath = "assets/fonts/JetBrainsMono-Regular.ttf";
	fontLoadConfig.fontSize = 18;
	MK::AssetManager::loadFont("font0", fontLoadConfig);

	// Load model
	MK::AssetManager::loadModel("model0", { "assets/models/ball.glb" });
	MK::AssetManager::loadModel("model1", { "assets/models/plane.glb" });


	// Push Layers
	MK::Application::pushLayer(MakeRef<MK::GameLayer>());
	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}