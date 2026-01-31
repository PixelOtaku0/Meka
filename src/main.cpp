#include <iostream>
#include <application.hpp>

#include <Game/Game.hpp>


int main() {

	// Application Specification.
	MK::AppSpec spec;
	spec.Width = 1280;
	spec.Height = 720;
	spec.Title = "MineKraft";

	// Init Application
	MK::Application::Init(spec);

	// Load Assets
	MK::AssetManager::loadTexture("block", "C:/Users/ncube/Other_projects/MineKraft/assets/images/block.png");

	// Push Layers
	MK::Application::pushLayer(
		MakeRef<MK::GameLayer>()
	);

	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}