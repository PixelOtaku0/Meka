#include <renderer.hpp>
#include <shader.hpp>
#include <glad/glad.h>

namespace MK {

	// Vertex3D
	Vertex3D::Vertex3D(std::array<f32, 3> position, std::array<f32, 3> normal, std::array<f32, 2> uv)
		: position(position), normal(normal), uv(uv) {
	}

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
			layout (location = 2) out vec2 UV;

			uniform mat4 u_View;
			uniform mat4 u_Proj;
			uniform mat4 u_Model;

			void main() {
				gl_Position = u_Proj * u_View * u_Model * vec4(aPos, 1.0);
				FragPos = vec3(u_Model * vec4(aPos, 1.0));
				Norm = mat3(transpose(inverse(u_Model))) * aNorm;
				UV = aUV;
			}
		)";

		shaderCreateConfig.fragSrc = R"(
			#version 430 core
		
			layout (location = 0) in vec3 FragPos;
			layout (location = 1) in vec3 Norm;
			layout (location = 2) in vec2 UV;

			layout (location = 0) out vec4 fragCol;

			// Material Stuff
			uniform sampler2D diffuse;
			uniform sampler2D specular;
			uniform float     shininess;

			struct Light {
				vec4 lightVector;

				vec3 ambient;
				vec3 diffuse;
				vec3 specular;

				float constant;
				float linear;
				float quadratic;
			};

			uniform Light u_Light;
			uniform vec3 u_ViewPos;
			uniform vec3 u_lightColor;

			void main() {

				// Required
				vec3 lightDir = vec3(0.0f);
				float attenuation = 1.0f;

				if (u_Light.lightVector.w < 0.01) {
					lightDir = normalize(-u_Light.lightVector.xyz);
				} else {
					vec3 displacement = u_Light.lightVector.xyz - FragPos;
					lightDir = normalize(displacement);

					float distance = length(displacement);
					attenuation = 1.0 / (u_Light.constant + u_Light.linear * distance + u_Light.quadratic * distance * distance);
				}
				vec3 normal = normalize(Norm);
				vec3 viewDir = normalize(u_ViewPos - FragPos);
				vec3 reflectDir = reflect(-lightDir, normal);

				// Phong Lighting
				vec3 ambient  = vec3(0.1) * texture(diffuse, UV).rgb * u_Light.ambient;
				vec3 diffuse  = vec3(1.0) * texture(diffuse, UV).rgb * max(dot(normal, lightDir), 0.0) * u_Light.diffuse;
				vec3 specular = vec3(1.0) * texture(specular, UV).rgb * pow(max(dot(viewDir, reflectDir), 0.0), shininess) * u_Light.specular;

				// Result
				vec3 outColor = vec3(attenuation) * (ambient + diffuse + specular);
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

		// Camera stuff
		shader->SetMat4("u_Proj", m_sceneData.proj);				// The Camera's Projection Matrix
		shader->SetMat4("u_View", m_sceneData.view);				// The Camera's View Matrix
		shader->SetVec3("u_ViewPos", m_sceneData.viewPos);			// The Camera's Position in world space

		// Set the lights and stuff
		shader->SetVec4("u_Light.lightVector", { 5.0f, 5.0f, 5.0f, 1.0f });

		shader->SetVec3("u_Light.ambient", { 0.4f, 0.35f, 0.2f });
		shader->SetVec3("u_Light.diffuse", { 0.7f, 0.65f, 0.5f });
		shader->SetVec3("u_Light.specular", { 1.0f, 1.0f, 0.9f });

		shader->SetFloat("u_Light.constant", 1.0f);
		shader->SetFloat("u_Light.linear", 0.045f);
		shader->SetFloat("u_Light.quadratic", 0.0075f);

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

				// Set Transform
				mat4 u_Model = ComposeMat4(drawCmd.transform.position, drawCmd.transform.rotation, drawCmd.transform.scale);
				shader->SetMat4("u_Model", u_Model);

				// Set Material
				shader->SetTexture("diffuse", AssetManager::getTexture(mesh.material.diffuse)->getID(), 0);
				shader->SetTexture("specular", AssetManager::getTexture(mesh.material.specular)->getID(), 1);
				shader->SetFloat("shininess", 32.0f);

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