#include <Meka/Meka.hpp>
#include "TestLayer.hpp"

#define __DEBUG__

i32 main() {

	MK::AppSpec spec = {};
	spec.Title = "UI-Test";
	spec.Width = 1280;
	spec.Height = 720;

	std::cout << "Init\n";
	MK::Application::Init(spec);

	// Load Texture.
	MK::TextureSettings settings = {};
	settings.MIN_FILTER = MK::TextureMinFilter::NEAREST;
	settings.MAG_FILTER = MK::TextureMagFilter::NEAREST;

	std::cout << "LoadTexture\n";
	MK::AssetManager::loadTexture("test", { "assets/images/YT_icon.png" }, settings);


	// Load font.
	MK::FontLoadConfig loadConfig = {};
	loadConfig.fontPath = "assets/fonts/JetBrainsMono-Regular.ttf";
	loadConfig.fontSize = 18;
	loadConfig.atlasSize = 256;
	MK::AssetManager::loadFont("font0", loadConfig);



	MK::Application::pushLayer(MakeRef<MK::TestLayer>());
	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}