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

			layout (location = 0) out vec3 FragPos;
			layout (location = 1) out vec3 Norm;

			uniform mat4 u_View;
			uniform mat4 u_Proj;
			uniform mat4 u_Model;

			void main() {
				gl_Position = u_Proj * u_View * u_Model * vec4(aPos, 1.0);
				FragPos = vec3(u_Model * vec4(aPos, 1.0));
				Norm = mat3(transpose(inverse(u_Model))) * aNorm;
			}
		)";

		shaderCreateConfig.fragSrc = R"(
			#version 430 core
		
			layout (location = 0) in vec3 FragPos;
			layout (location = 1) in vec3 Norm;

			layout (location = 0) out vec4 fragCol;

			uniform vec3 u_ViewPos;

			void main() {
				vec3 ObjectColor = vec3(1.0, 0.5, 0.5);
				vec3 lightColor = vec3(1.0, 1.0, 1.0);
				vec3 normal = normalize(Norm);
				vec3 lightDir = normalize(vec3(0.0, 10.0, 0.0) - FragPos);

				// Ambient
				vec3 ambient = 0.1 * lightColor;

				// Diffuse
				vec3 diffuse = max(dot(normal, lightDir), 0.0) * lightColor;

				// Specular
				vec3 viewDir = normalize(u_ViewPos - FragPos);
				vec3 reflectDir = reflect(-lightDir, normal);
				vec3 specular = 0.5 * pow(max(dot(viewDir, reflectDir), 0.0), 32.0) * lightColor;

				// Result
				vec3 outColor = (ambient + diffuse + specular) * ObjectColor;

				fragCol = vec4(outColor, 1.0);
			}
		)";

		m_ModelShader = AssetManager::makeShader("ModelShader", shaderCreateConfig);

	}

	void Renderer::begin(const RenderScene& sceneData) {
		m_sceneData = sceneData;
	}
	void Renderer::end() {

		// Get Model shader and bind
		Ref<Shader> shader = AssetManager::getShader(m_ModelShader);
		shader->bind();

		shader->SetVec3("u_ViewPos", m_sceneData.viewPos);			// The Camera's Position in world space
		shader->SetMat4("u_Proj", m_sceneData.proj);				// The Camera's Projection Matrix
		shader->SetMat4("u_View", m_sceneData.view);				// The Camera's View Matrix

		// Set the lights and stuff
		// ...

		// go through all the draw commands
		for (auto& drawCmd : m_drawCommands) {
			Ref<Model> model = AssetManager::getModel(drawCmd.handle);

			for (auto& mesh : model->meshes) {

				// don't draw if there's not enough geometry to work with.
				if (mesh.indices.size() < 3) continue;

				// bind OpenGL wrappers
				mesh.vao.bind();
				mesh.vbo.bind();
				mesh.ibo.bind();

				// Set uniforms
				mat4 u_Model = mat4(1.0f);
				u_Model = glm::translate(u_Model, drawCmd.transform.position);
				u_Model = glm::rotate(u_Model, drawCmd.transform.rotation.x, vec3(1.0f, 0.0f, 0.0f));
				u_Model = glm::rotate(u_Model, drawCmd.transform.rotation.y, vec3(0.0f, 1.0f, 0.0f));
				u_Model = glm::rotate(u_Model, drawCmd.transform.rotation.z, vec3(0.0f, 0.0f, 1.0f));
				u_Model = glm::scale(u_Model, drawCmd.transform.scale);
				shader->SetMat4("u_Model", u_Model);

				// Draw Stuff
				glDrawElements(GL_TRIANGLES, static_cast<u32>(mesh.indices.size()), GL_UNSIGNED_INT, (const void*)0);

				// unbind OpenGL wrapers
				mesh.vao.unbind();
			}
		}

		// Clear Command Vector
		m_drawCommands.clear();
	}

	void Renderer::submit(AssetHandle handle, const TransformComponent& transform) {

		DrawCmd drawCmd = {};
		drawCmd.handle = handle;
		drawCmd.transform = transform;

		m_drawCommands.push_back(drawCmd);
	}

} // MK