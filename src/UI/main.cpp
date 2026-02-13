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

	// Assets
	MK::AssetManager::makeShader("UI",
		R"(
		#version 430 core
		layout (location = 0) in vec2 aPos;

		void main() {
			gl_Position = vec4(aPos.x, aPos.y, 0.0, 1.0);
		})",

		R"(
		#version 430 core
		layout (location = 0) out vec4 fragCol;

		void main() {
			fragCol = vec4(1.0, 0.0, 0.0, 1.0);
		})"
	);

	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}