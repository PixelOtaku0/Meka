#include "TestLayer.hpp"
#include <model.hpp>

static f32 FPS = 60.0f;

namespace MK {

	static AssetHandle shader0 = {};
	static AssetHandle font0 = {};
	static AssetHandle test = {};
	static AssetHandle model0 = {};


	void TestLayer::OnAttach() {

		ShaderCreateConfig cfg = {};

		cfg.vertSrc = R"(
			#version 430 core

			layout (location = 0) in vec3 aPos;
			layout (location = 1) in vec3 aNorm;
			layout (location = 2) in vec2 aUV;

			layout (location = 0) out vec3 Norm;
			layout (location = 1) out vec2 UV;

			uniform mat4 MV;

			void main() {
				gl_Position = MV * vec4(aPos, 1.0);
				Norm = aNorm;
				UV = aUV;
			}
		)";

		cfg.fragSrc = R"(
			#version 430 core

			layout (location = 0) in vec3 Norm;
			layout (location = 1) in vec2 UV;

			layout (location = 0) out vec4 fragCol;

			void main() {
				fragCol = vec4(abs(Norm), 1.0);
			}
		)";

		shader0 = AssetManager::makeShader("shader0", cfg);


		// get handles.
		font0 = AssetManager::getHandle("font0");
		test = AssetManager::getHandle("test");
		model0 = AssetManager::getHandle("model0");

	}
	void TestLayer::OnDetach() {

	}
	void TestLayer::OnUpdate(f32 dt) {

		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		Ref<Shader> _shader0 = AssetManager::getShader(shader0);
		_shader0->bind();

		Ref<Model> _model0 = AssetManager::getModel(model0);
		for (auto& mesh : _model0->meshes) {
			mesh.vao.bind();
			mesh.vbo.bind();
			mesh.ibo.bind();
			glDrawElements(GL_TRIANGLES, mesh.indices.size(), GL_UNSIGNED_INT, (const void*)0);
			mesh.vao.unbind();
		}

	}
	void TestLayer::OnUIRender(UI::UIContext& ui) {

		ivec2 m = Input::GetMousePos();

		AssetHandle fontAtlasHandle = AssetManager::getFont(font0)->getAtlasHandle();


		UI::Widget::Style panelStyle = {};
		panelStyle.color = { 0.5f, 0.4f, 0.3f, 0.6f };
		panelStyle.rounding = 12.0f;
		ui.overlay({ 0.0, 0.0, 640.0f, 640.0f }, panelStyle);
		ui.image({ 4.0f, 4.0f, 256.0f, 256.0f }, fontAtlasHandle);
		ui.text(font0, "0123456789.\nthe quick brown fox jumped over the lazy dog.\nTHE QUICK BROWN FOX JUMPED OVER THE LAZY DOG.", { 8.0f, 264.0f }, {});
		ui.end();

		UI::Widget::Style s = {};
		s.color = { 1.0f, 0.0, 0.0, 1.0 };
		s.rounding = 16.0f;
		ui.quad({ (f32)m.x, (f32)m.y, 64.0f, 64.0f }, s);

	}

} // MK