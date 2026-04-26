#include <Meka/Meka.hpp>
#include <Editor.hpp>

#define __DEBUG__

int main() {

	MK::AppSpec spec = {};
	spec.Title = "Editor";
	spec.Width = 1280;
	spec.Height = 720;

	MK::Application::Init(spec);

	MK::Application::pushLayer(MakeRef<MK::Editor>());

	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}