#include <Meka/Meka.hpp>
#include <Editor.hpp>

i32 main(i32 argc, char** argv) {

	// Check if the user entered the project path, and check if the project path is also a valid 'Meka' project.
	ASSERT((argc >= 2), "Expected project path!!!");
	ASSERT((std::filesystem::exists(path(argv[1]) / ".meka")), "Expected the first arguement to be a valid project path. Try ./executable.exe <path to project>");

	mk::AppSpec spec = {};
	spec.Title = "Editor";
	spec.Width = 800;
	spec.Height = 600;
	spec.ProjectPath = path(argv[1]).lexically_normal();

	// Init, Run, and Shutdown Application
	mk::Application::Init(spec);

	mk::Application::pushLayer(mk::MakeRef<mk::Editor>());
	mk::Application::Run();
	mk::Application::Shutdown();

	return 0;
}