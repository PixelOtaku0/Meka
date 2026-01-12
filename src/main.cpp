#include <iostream>
#include <application.hpp>

class TestLayer : public MK::Layer {
public:

	virtual void OnAttach() override {
		std::cout << "Layer Attached\n";
	}
	virtual void OnDetach() override {
		std::cout << "Layer Dettached\n";
	}

	virtual void OnUpdate(f32 dt) override {
		std::cout << "Layer Updated\n";
	}
};


int main() {

	// Application Specification.
	MK::AppSpec spec;
	spec.Width = 1280;
	spec.Height = 720;
	spec.Title = "MineKraft";

	// Init Application
	MK::Application::Init(spec);

	MK::Application::pushLayer(
		MakeRef<TestLayer>()
	);

	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}