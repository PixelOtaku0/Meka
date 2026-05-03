#define __DEBUG__
#include <Meka/Meka.hpp>
#include <Editor.hpp>


int main() {

	MK::AppSpec spec = {};
	spec.Title = "Editor";
	spec.Width = 1280;
	spec.Height = 720;

	MK::Application::Init(spec);

	// Load model
	MK::AssetManager::loadModel("model0", { "assets/models/plane.glb" });

	MK::Application::pushLayer(MakeRef<MK::Editor>());

	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}