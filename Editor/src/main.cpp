#include <Meka/Meka.hpp>
#include <Editor.hpp>

i32 main(i32 argc, char** argv) {

	// Check if the user entered the project path, and check if the project path is also a valid 'Meka' project.
	ASSERT((argc >= 2), "Expected project path!!!");
	ASSERT((std::filesystem::exists(path(argv[1]) / ".meka")), "Expected the first arguement to a valid project directory!!!");
	// TODO: Finish the whole project thingy and add serialization and stuff.

	MK::AppSpec spec = {};
	spec.Title = "Test";
	spec.Width = 1280;
	spec.Height = 768;
	spec.ProjectPath = path(argv[1]).lexically_normal();

	MK::Application::Init(spec);
	MK::Application::pushLayer(MakeRef<MK::Editor>());
	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}