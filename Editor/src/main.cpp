#include <Meka/Meka.hpp>
#include <Editor.hpp>

i32 main(i32 argc, char** argv) {

	path projectPath = path(argv[1]) / ".meka";
	
	// Check if the user entered the project path, and check if the project path is also a valid 'Meka' project.
	MK_ASSERT((argc >= 2), "Main", "Expected image path!!!");
	MK_ASSERT((std::filesystem::exists(projectPath)), "Main", "Expected the first arguement to be a valid project path. Try ./executable.exe <path to image>");
	
	// Init, Run, and Shutdown Application
	mk::Application::Init(path(argv[1]).lexically_normal());
	mk::Application::pushLayer(mk::MakeRef<mk::Editor>());
	mk::Application::Run();
	mk::Application::Shutdown();

	return 0;
}