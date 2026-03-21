#include <renderer.hpp>
#include <shader.hpp>
#include <glad/glad.h>

namespace MK {

	// Vertex3D
	Vertex3D::Vertex3D(std::array<f32, 3> position, std::array<f32, 3> normal, std::array<f32, 2> uv)
		: position(position), normal(normal), uv(uv) {}

	// Renderer

	Renderer::Renderer() {

		// Make Model Shader
		ShaderCreateConfig shaderCreateConfig = {};

		shaderCreateConfig.vertSrc = R"(
			#version 430 core

			layout (location = 0) in vec3 aPos;
			layout (location = 1) in vec3 aNorm;
			layout (location = 2) in vec2 aUV;

			uniform mat4 u_VP;

			void main() {
				gl_Position = u_VP * vec4(aPos, 1.0);
			}
		)";

		shaderCreateConfig.fragSrc = R"(
			#version 430 core

			layout (location = 0) out vec4 fragCol;

			void main() {
				fragCol = vec4(1.0, 0.5, 0.5, 1.0);
			}
		)";

		ModelShader = AssetManager::makeShader("ModelShader", shaderCreateConfig);

	}

	void Renderer::begin(const mat4& Proj, const mat4& View) {
		m_proj = Proj;
		m_view = View;
	}
	void Renderer::end() {

	}

	void Renderer::submit(AssetHandle handle) const {

		// Get the required assets
		Ref<Shader> shader = AssetManager::getShader(ModelShader);
		Ref<Model> model = AssetManager::getModel(handle);

		// Bind shader and set shared uniforms
		shader->bind();
		shader->SetMat4("u_VP", m_proj * m_view);

		// Go through every mesh in the model
		for (auto& mesh : model->meshes) {

			std::cout << "Drawing mesh ...\n";
			std::cout << "    vertex cnt: " << mesh.vertices.size() << std::endl;
			std::cout << "    index cnt: " << mesh.indices.size() << std::endl << std::endl;

			// don't draw if there's not enough geometry to work with.
			if (mesh.indices.size() < 3) continue;

			// bind OpenGL wrappers
			mesh.vao.bind();
			mesh.vbo.bind();
			mesh.ibo.bind();

			// Set uniforms
			// ...

			// Draw Stuff
			glDrawElements(GL_TRIANGLES, static_cast<u32>(mesh.indices.size()), GL_UNSIGNED_INT, (const void*)0);

			// unbind OpenGL wrapers
			mesh.vao.unbind();
		}
	}

} // MK