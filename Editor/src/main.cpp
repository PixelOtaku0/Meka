#include <Meka/Meka.hpp>
#include <Editor.hpp>

#include <graphics/buffer.hpp>
#include <graphics/vertexArray.hpp>

struct vert {
	vec2 position;
	vec2 uv;
};


class test : public MK::Layer {
public:
	test() = default;

	virtual void OnAttach() {

		standardShaderHandle = MK::AssetManager::loadShader("Project/shaders/test.mksa");
		
		f32 verts[] = {
			 0.5, -0.5,		0.0, 1.0,
			-0.5, -0.5,		1.0, 1.0,
			-0.5,  0.5,		1.0, 0.0,
			 0.5,  0.5,		0.0, 0.0,
		};
		u32 indices[] = {
			0, 1, 2,
			2, 3, 0
		};

		vao.bind();

		MK::VertexLayout layout = {};
		layout.attributes = {
			{ 0, MK::AttributeType::FLOAT2, false, offsetof(vert, position) },
			{ 1, MK::AttributeType::FLOAT2, false, offsetof(vert, uv) }
		};

		vbo.create(verts, sizeof(verts));
		vao.setVertexBuffer(0, vbo, layout);

		ibo.create(indices, sizeof(indices));
		vao.setIndexBuffer(ibo);

		vao.unbind();

	}
	virtual void OnEvent(MK::Event& e) {
		MK::EventDispatcher d(e);

		d.dispatch<MK::WindowCloseEvent>([&](MK::WindowCloseEvent& e) -> bool {
			MK::Application::Terminate();
			return true;
		});
	}
	virtual void OnUpdate(f32 dt) {

		glClear(GL_COLOR_BUFFER_BIT);
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

		Ref<MK::Shader> standardShader = MK::AssetManager::getShader(standardShaderHandle);
		standardShader->bind();

		vao.bind();
		glDrawElements(GL_TRIANGLES, ibo.count(), GL_UNSIGNED_INT, (const void*)0);
		vao.unbind();
	}

private:

	MK::AssetHandle standardShaderHandle = {};

	MK::_VertexArray vao;
	MK::_VertexBuffer vbo;
	MK::_IndexBuffer ibo;

};


i32 main(i32 argc, char** argv) {

	// Check if the user entered the project path, and check if the project path is also a valid 'Meka' project.
	ASSERT((argc >= 2), "Expected project path!!!");
	ASSERT((std::filesystem::exists(path(argv[1]) / ".meka")), "Expected the first arguement to a valid project directory!!!");
	// TODO: Finish the whole project thingy and add serialization and stuff.

	MK::AppSpec spec = {};
	spec.Title = "Test";
	spec.Width = 800;
	spec.Height = 800;
	spec.ProjectPath = path(argv[1]).lexically_normal();

	MK::Application::Init(spec);
	MK::Application::pushLayer(MakeRef<test>());
	MK::Application::Run();
	MK::Application::Shutdown();

	return 0;
}