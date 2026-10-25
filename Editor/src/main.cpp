#include <Meka/Meka.hpp>
// #include <Editor.hpp>

class Test : public mk::Layer {
public:
	virtual void OnEvent(mk::Event& e) override {
		mk::EventDispatcher d(e);

		d.dispatch<mk::WindowCloseEvent>(
			[](mk::WindowCloseEvent& e) -> bool {
				mk::Application::Terminate();
				return true;
			}
		);

		d.dispatch<mk::MouseMovedEvent>(
			[](mk::MouseMovedEvent& e) -> bool {
				MK_TRACE("Test", "The mouse is at: ({}, {})", e.x, e.y);
				return false;
			}
		);
	}

	virtual	void OnUpdate(f32 dt) override {
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
	}
};

i32 main(i32 argc, char** argv) {

	// Check if the user entered the project path, and check if the project path is also a valid 'Meka' project.
	MK_ASSERT((argc >= 2), "Main", "Expected project path!!!");
	MK_ASSERT((std::filesystem::exists(path(argv[1]) / ".meka")), "Main", "Expected the first arguement to be a valid project path. Try ./executable.exe <path to project>");

	// Init, Run, and Shutdown Application
	mk::Application::Init(path(argv[1]).lexically_normal());
	mk::Application::pushLayer(mk::MakeRef<Test>());
	mk::Application::Run();
	mk::Application::Shutdown();

	return 0;
}