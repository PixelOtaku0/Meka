#include <Meka/Meka.hpp>
#include <ModelViewer.hpp>

#define __DEBUG__

int main() {

	MK::AppSpec spec = {};
	spec.Title = "Model Viewer";
	spec.Width = 1280;
	spec.Height = 720;

	MK::Application::Init(spec);

	MK::Application::pushLayer(MakeRef<MK::ModelViewerLayer>());

	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}