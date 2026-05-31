#define __DEBUG__
#include <Meka/Meka.hpp>
#include <Editor.hpp>


int main() {

	MK::AppSpec spec = {};
	spec.Title = "Editor";
	spec.Width = 1280;
	spec.Height = 720;

	MK::Application::Init(spec);

	// Load models
	MK::AssetManager::loadModel("assets/models/plane.glb", { "assets/models/plane.glb" });
	MK::AssetManager::loadModel("assets/models/ball.glb", { "assets/models/ball.glb" });

	MK::Application::pushLayer(MakeRef<MK::Editor>());

	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}