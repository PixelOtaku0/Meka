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

			// Camera position in world space
			uniform vec3 u_ViewPos;

			// The mesh's material properties
			uniform sampler2D u_diffuse;
			uniform sampler2D u_specular;
			uniform float     u_shininess;

			// An object that brings illumination/luminance to a scene
			struct Light {
				vec4 lightVector;

				vec3 ambient;
				vec3 diffuse;
				vec3 specular;

				float constant;
				float linear;
				float quadratic;
			};
			
			#define MAX_LIGHT_CNT 16
			uniform int u_LightCnt;
			uniform Light u_Lights[MAX_LIGHT_CNT];


			// compute light contribution of a single light.		
			vec3 computeLighting(Light light, vec3 normal, vec3 viewDir, vec3 diffuse, vec3 specular);


			void main() {

				vec3 normal = normalize(Norm);
				vec3 viewDir = normalize(u_ViewPos - FragPos);

				vec3 diffuse = texture(u_diffuse, UV).rgb;
				vec3 specular = texture(u_specular, UV).rgb;

				float ambientStrength = 0.1;
				vec3 outColor = vec3(ambientStrength) * diffuse;

				for (int i = 0; i < u_LightCnt; i++) {
					outColor += computeLighting(u_Lights[i], normal, viewDir, diffuse, specular);
				}

				fragCol = vec4(outColor, 1.0);
			}


			vec3 computeLighting(Light light, vec3 normal, vec3 viewDir, vec3 diffuse, vec3 specular) {

				vec3 lightDir = vec3(0.0f);
				float attenuation = 1.0f;

				if (light.lightVector.w == 0.0) {
					lightDir = normalize(-light.lightVector.xyz);

				} else {
					vec3 displacement = light.lightVector.xyz - FragPos;
					lightDir = normalize(displacement);

					float distance = length(displacement);
					attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * distance * distance);

				}

				vec3 reflectDir = reflect(-lightDir, normal);
				vec3 halfwayDir = normalize(lightDir + viewDir);

				vec3 a  = vec3(0.15) * diffuse * light.ambient;
				vec3 d  = vec3(1.00) * diffuse * max(dot(normal, lightDir), 0.0) * light.diffuse;
				vec3 s = vec3(1.00) * specular * pow(max(dot(halfwayDir, reflectDir), 0.0), u_shininess) * light.specular;

				return vec3(attenuation) * (d + s);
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
		shader->SetInt("u_LightCnt", static_cast<i32>(m_sceneData.lights.size()));

		for (i32 i = 0; i < m_sceneData.lights.size(); i++) {

			str name = "u_Lights[" + std::to_string(i) + "]";

			shader->SetVec4(name + ".lightVector", m_sceneData.lights[i].lightVector);

			shader->SetVec3(name + ".ambient", m_sceneData.lights[i].ambient);
			shader->SetVec3(name + ".diffuse", m_sceneData.lights[i].diffuse);
			shader->SetVec3(name + ".specular", m_sceneData.lights[i].specular);

			shader->SetFloat(name + ".constant", m_sceneData.lights[i].constant);
			shader->SetFloat(name + ".linear", m_sceneData.lights[i].linear);
			shader->SetFloat(name + ".quadratic", m_sceneData.lights[i].quadratic);
		}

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
				shader->SetTexture("u_diffuse", AssetManager::getTexture(mesh.material.diffuse)->getID(), 0);
				shader->SetTexture("u_specular", AssetManager::getTexture(mesh.material.specular)->getID(), 1);
				shader->SetFloat("u_shininess", 8.0f);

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