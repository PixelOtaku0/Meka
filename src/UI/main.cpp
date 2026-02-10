#include <UI/UI.hpp>
#include <application.hpp>

i32 main() {

	// Application Specification.
	MK::AppSpec spec;
	spec.Width = 1280;
	spec.Height = 720;
	spec.Title = "UI-Test";

	// Application
	MK::Application::Init(spec);

	MK::Application::pushLayer(
		MakeRef<MK::UILayer>()
	);

	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}