#include <Meka/Meka.hpp>
#include <Meka/include/memory.hpp>

class MemoryTest : public mk::Layer {
private:

public:
    MemoryTest() = default;

    virtual void OnAttach() override {

    }
    virtual void OnEvent(mk::Event& e) override {

    }
    virtual void OnUpdate(f32 dt) override {

    }
};

i32 main() {

    path projectPath = "Project";

	// Check if the user entered the project path, and check if the project path is also a valid 'Meka' project.
	MK_ASSERT((argc >= 2), "Main", "Expected image path!!!");
	MK_ASSERT((std::filesystem::exists(projectPath / ".meka")), "Main", "Expected the first arguement to be a valid project path. Try ./executable.exe <path to image>");

	// Init, Run, and Shutdown Application
	mk::Application::Init("Project");
	mk::Application::pushLayer(mk::MakeRef<MemoryTest>());
	mk::Application::Run();
	mk::Application::Shutdown();

	return 0;
}