#include <ModelViewer.hpp>

namespace MK {

	void ModelViewerLayer::OnAttach() {

		// Setup OpenGL Objects
		verts = {
			-0.5f, -0.5f,
			 0.0f,  0.5f,
			 0.5f, -0.5f,
		};

		indices = {
			0, 1, 2
		};

		vao.bind();

		vbo.bind();
		vbo.setData(verts.data(), verts.size() * sizeof(f32));
		vbo.setLayout({
			AttribType::FLOAT2
		});

		ibo.bind();
		ibo.setData(indices.data(), indices.size() * sizeof(u32));

		vao.unbind();

		// Make the shader
		ShaderCreateConfig shaderCreateConfig0 = {};
		shaderCreateConfig0.vertSrc = R"(
			#version 430 core

			layout (location = 0) in vec2 aPos;

			void main() {
				gl_Position = vec4(aPos, 0.0, 1.0);
			}
		)";
		shaderCreateConfig0.fragSrc = R"(
			#version 430 core

			layout (location = 0) out vec4 fragColor;

			void main() {
				fragColor = vec4(1.0, 0.0, 0.0, 1.0);
			}
		)";

		shader0 = AssetManager::makeShader("shader0", shaderCreateConfig0);

		// Configure FrameBuffer
		FrameBufferCreateConfig config = {};
		config.width = 640;
		config.height = 360;
		config.depthAttachment = TextureFormat::D24S8;
		config.colorAttachments = { TextureFormat::RGBA };

		fbo.setData(config);

	}
	void ModelViewerLayer::OnDetach() {
		ibo.del();
		vbo.del();
		vao.del();
	}
	void ModelViewerLayer::OnUpdate(f32 dt) {


		glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		Ref<Shader> shader = AssetManager::getShader(shader0);
		shader->bind();

		vao.bind();
		vbo.bind();
		ibo.bind();
		glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, (void*)0);
		vao.unbind();

	}
	void ModelViewerLayer::OnUIRender(UI::UIContext& ui) {
		// ui.texture({ 0.0f, 0.0f, 640.0f, 360.0f }, fbo.getColorAttachmentID(0));
	}

} // MK