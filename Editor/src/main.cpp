#include <Meka/Meka.hpp>
#include <Editor.hpp>

class Test : public mk::Layer {
public:

	virtual void OnAttach() {

		mk::AssetHandle sphereHandle = mk::AssetManager::loadModel("Project/models/sphere.glb", {});
		mk::Ref<mk::Model> sphereRef = mk::AssetManager::getModel(sphereHandle);

		std::stringstream ss;

		if (sphereRef) {

			for (auto& [name, mesh] : sphereRef->getMeshes()) {
				ss << std::format("\n{0} Mesh {0}\n\n", mk::CharMul('=', 17));


				// print out all the vertices
				ss << std::format("// vertex count = {}\n", mesh.vertices.size());
				ss << std::format("std::vector<f32> vertices (\n");
				for (auto& v : mesh.vertices) {
					ss << std::format("\t{}, {}, {},\n", v.position[0], v.position[1], v.position[2]);
				}
				ss << std::format(")\n\n");


				// print out all the indices
				ss << std::format("// index count = {}\n", mesh.indices.size());
				ss << std::format("std::vector<u32> indices = (\n");
				for (u64 i = 0; i < floor(mesh.indices.size() / 3); i++) {
					ss << std::format("\t{}, {}, {},\n", mesh.indices[i * 3 + 0], mesh.indices[i * 3 + 1], mesh.indices[i * 3 + 2]);
				}
				ss << std::format(")\n\n");


				ss << std::format("\n{}\n\n", mk::CharMul('=', 40));
			}

		}

		str sphereData = ss.str();
		mk::writeF("sphereData.txt", sphereData);
		mk::println("Done!!!");
		
	};
	virtual void OnDetach() {

	};
	virtual void OnEvent(mk::Event& e) {
		mk::EventDispatcher d(e);

		d.dispatch<mk::WindowCloseEvent>([](mk::WindowCloseEvent& e) -> bool {
			mk::Application::Terminate();
			return false;
		});
	};
	virtual void OnUpdate(f32 dt) {

		// Clear default frame buffer attachments.
		glClearColor(0.3f, 0.2f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

	};
	virtual void OnUIRender() {
		
	};

private:

};





i32 main(i32 argc, char** argv) {

	// Check if the user entered the project path, and check if the project path is also a valid 'Meka' project.
	ASSERT((argc >= 2), "Expected project path!!!");
	ASSERT((std::filesystem::exists(path(argv[1]) / ".meka")), "Expected the first arguement to be a valid project path. Try ./executable.exe <path to project>");

	mk::AppSpec spec = {};
	spec.Title = "Test";
	spec.Width = 1280;
	spec.Height = 768;
	spec.ProjectPath = path(argv[1]).lexically_normal();

	// Init, Run, and Shutdown Application
	mk::Application::Init(spec);

	mk::Application::pushLayer(mk::MakeRef<Test>());
	mk::Application::Run();
	mk::Application::Shutdown();

	return 0;
}