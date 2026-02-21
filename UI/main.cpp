#include <Meka/Meka.hpp>
#include "UILayer.hpp"

i32 main() {

	MK::AppSpec spec = {};
	spec.Title = "UI-Test";
	spec.Width = 1280;
	spec.Height = 720;

	MK::Application::Init(spec);

	auto wt = MK::AssetManager::makeTexture("White", 1, 1, 1);
	u8 data = 0xff;
	MK::setTextureData(wt, &data);

	MK::AssetManager::loadFont("JBM", "C:/Dev/Meka/assets/fonts/OpenSans-Regular.ttf", 48);

	MK::Application::pushLayer(MakeRef<MK::UILayer>());

	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}