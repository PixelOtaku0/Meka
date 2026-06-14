#include <Meka/Meka.hpp>
#include <Editor.hpp>


int main() {

	MK::AppSpec spec = {};
	spec.Title = "Editor";
	spec.Width = 1280;
	spec.Height = 720;

	MK::Application::Init(spec);

	// test shader loader thingy
	MK::Shader::Load("assets/shaders/shader0.mksa");

	// MK::Application::pushLayer(MakeRef<MK::Editor>());

	// MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}