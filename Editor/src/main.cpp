#include <Meka/Meka.hpp>
#include <Editor.hpp>


int main() {

	MK::AppSpec spec = {};
	spec.Title = "Editor";
	spec.Width = 1280;
	spec.Height = 720;

	MK::Application::Init(spec);

	MK::Application::pushLayer(MakeRef<MK::Editor>());

	MK::Application::Run();

	std::cout << "Preparing to shut down\n";

	MK::Application::Shutdown();

	return 0;
}