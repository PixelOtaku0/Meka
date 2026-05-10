#include <renderer.hpp>
#include <shader.hpp>
#include <texture.hpp>
#include <glad/glad.h>

namespace MK {

	// Vertex3D
	Vertex3D::Vertex3D(std::array<f32, 3> position, std::array<f32, 3> normal, std::array<f32, 2> uv) : position(position), normal(normal), uv(uv) {}

	// DrawCmd
	DrawCmd::DrawCmd(AssetHandle handle, const TransformComponent& transform) : handle(handle), transform(transform) {}

	// Renderer

	// Initialize the global window instance.
	Renderer* Renderer::m_instance = nullptr;

	void Renderer::Init() {
		if (m_instance == nullptr) {
			m_instance = new Renderer();
		}
	}

	void Renderer::Shutdown() {
		if (m_instance != nullptr) {
			delete m_instance;
			m_instance = nullptr;
		}
	}

	Renderer::Renderer() {

		// Make Model Shader
		ShaderCreateConfig shaderCreateConfig0 = {};
		shaderCreateConfig0.vertSrc = R"(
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
		shaderCreateConfig0.fragSrc = R"(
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


			// The skybox, used for environment mapping
			uniform samplerCube u_skyBox;


			// compute light contribution of a single light.		
			vec3 computeLighting(Light light, vec3 normal, vec3 viewDir, vec3 diffuse, vec3 specular);
			vec3 computeEnvironmentLighting(vec3 normal, vec3 indicence);


			void main() {

				vec3 normal = normalize(Norm);
				vec3 viewDir = normalize(u_ViewPos - FragPos);

				vec3 diffuse = texture(u_diffuse, UV).rgb;
				vec3 specular = texture(u_specular, UV).rgb;

				// Ambient lighting
				vec3 outColor = vec3(0.1) * diffuse;

				// Lighting from the environment (skyBox)			
				outColor += vec3(0.1) * computeEnvironmentLighting(normal, -viewDir);

				// Lighting from the lights
				for (int i = 0; i < u_LightCnt; i++) {
					outColor += computeLighting(u_Lights[i], normal, viewDir, diffuse, specular);
				}

				fragCol = vec4(outColor, 1.0);
			}


			vec3 computeLighting(Light light, vec3 normal, vec3 viewDir, vec3 diffuse, vec3 specular) {

				vec3 lightDir = vec3(0.0);
				float attenuation = 1.0;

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

				vec3 a = vec3(0.10) * diffuse * light.ambient;
				vec3 d = vec3(1.00) * diffuse * max(dot(normal, lightDir), 0.0) * light.diffuse;
				vec3 s = vec3(1.00) * specular * pow(max(dot(normal, reflectDir), 0.0), u_shininess) * light.specular;

				return vec3(attenuation) * (a + d + s);
			}

			vec3 computeEnvironmentLighting(vec3 normal, vec3 indicence) {
				return texture(u_skyBox, reflect(indicence, normal)).rgb;
			}
		)";
		m_ModelShader = AssetManager::makeShader("ModelShader", shaderCreateConfig0);



		// Make SkyBox Shader
		ShaderCreateConfig shaderCreateConfig1 = {};

		shaderCreateConfig1.vertSrc = R"(
			#version 430 core

			layout (location = 0) in vec3 aPos;
			layout (location = 1) in vec3 aNorm;
			layout (location = 2) in vec2 aUV;

			layout (location = 0) out vec3 TexCoord;

			uniform mat4 u_View;
			uniform mat4 u_Proj;

			void main() {
				TexCoord = aPos;
				vec4 TransformedPosition = u_Proj * u_View * vec4(aPos, 1.0);
				gl_Position = TransformedPosition.xyww;
			}
		)";

		shaderCreateConfig1.fragSrc = R"(
			#version 430 core
		
			layout (location = 0) in vec3 TexCoord;
			layout (location = 0) out vec4 fragCol;

			uniform samplerCube u_skyBox;

			void main() {
				fragCol = texture(u_skyBox, TexCoord);
			}
		)";
		m_SkyBoxShader = AssetManager::makeShader("SkyBoxShader", shaderCreateConfig1);



		// Cube vertices
		Vertex3D cubeVerts[] = {
			Vertex3D({-0.5, -0.5, 0.5}, {-1, 0, 0}, {0.375, 0}), Vertex3D({-0.5, 0.5, 0.5}, {-1, 0, 0}, {0.625, 0}), Vertex3D({-0.5, 0.5, -0.5}, {-1, 0, 0}, {0.625, 0}), Vertex3D({-0.5, -0.5, -0.5}, {-1, 0, 0}, {0.375, 0}),
			Vertex3D({-0.5, -0.5, -0.5}, {0, 0, -1}, {0.375, 0}), Vertex3D({-0.5, 0.5, -0.5}, {0, 0, -1}, {0.625, 0}), Vertex3D({0.5, 0.5, -0.5}, {0, 0, -1}, {0.625, 0}), Vertex3D({0.5, -0.5, -0.5}, {0, 0, -1}, {0.375, 0}),
			Vertex3D({0.5, -0.5, -0.5}, {1, 0, 0}, {0.375, 0}), Vertex3D({0.5, 0.5, -0.5}, {1, 0, 0}, {0.625, 0}), Vertex3D({0.5, 0.5, 0.5}, {1, 0, 0}, {0.625, 0}), Vertex3D({0.5, -0.5, 0.5}, {1, 0, 0}, {0.375, 0}),
			Vertex3D({0.5, -0.5, 0.5}, {0, 0, 1}, {0.375, 0}), Vertex3D({0.5, 0.5, 0.5}, {0, 0, 1}, {0.625, 0}), Vertex3D({-0.5, 0.5, 0.5}, {0, 0, 1}, {0.625, 0}), Vertex3D({-0.5, -0.5, 0.5}, {0, 0, 1}, {0.375, 0}),
			Vertex3D({-0.5, -0.5, -0.5}, {0, -1, 0}, {0.125, -1}), Vertex3D({0.5, -0.5, -0.5}, {0, -1, 0}, {0.375, -1}), Vertex3D({0.5, -0.5, 0.5}, {0, -1, 0}, {0.375, -1}), Vertex3D({-0.5, -0.5, 0.5}, {0, -1, 0}, {0.125, -1}),
			Vertex3D({0.5, 0.5, -0.5}, {0, 1, 0}, {0.625, 1}), Vertex3D({-0.5, 0.5, -0.5}, {0, 1, 0}, {0.875, 1}), Vertex3D({-0.5, 0.5, 0.5}, {0, 1, 0}, {0.875, 1}), Vertex3D({0.5, 0.5, 0.5}, {0, 1, 0}, {0.625, 1}),
		};

		// Cube indices
		u32 cubeIndices[] = {
			1, 0, 2, 2, 0, 3,
			5, 4, 6, 6, 4, 7,
			9, 8, 10, 10, 8, 11,
			13, 12, 14, 14, 12, 15,
			17, 16, 18, 18, 16, 19,
			21, 20, 22, 22, 20, 23,
		};


		m_skyBoxVAO.bind();

		m_skyBoxVBO.bind();
		m_skyBoxVBO.setData(cubeVerts, sizeof(cubeVerts));
		m_skyBoxVBO.setLayout({ AttribType::FLOAT3, AttribType::FLOAT3, AttribType::FLOAT2 });

		m_skyBoxIBO.bind();
		m_skyBoxIBO.setData(cubeIndices, sizeof(cubeIndices));

		m_skyBoxVAO.bind();


		TextureSettings textureSettings = {};
		textureSettings.MIN_FILTER = TextureMinFilter::LINEAR;
		textureSettings.MAG_FILTER = TextureMagFilter::LINEAR;

		CubeMapLoadConfig cubeMapLoadConfig0 = {};
		cubeMapLoadConfig0.Width = 64;
		cubeMapLoadConfig0.Height = 64;
		cubeMapLoadConfig0.Channels = TextureFormat::RGBA;
		cubeMapLoadConfig0.imagePaths = {
			"assets/images/skyBox1/00.jpg", "assets/images/skyBox1/01.jpg",
			"assets/images/skyBox1/02.jpg", "assets/images/skyBox1/03.jpg",
			"assets/images/skyBox1/04.jpg", "assets/images/skyBox1/05.jpg"
		};

		m_skyBox = CubeMap::Load(cubeMapLoadConfig0, textureSettings);

	}

	void Renderer::begin(const RenderScene& sceneData) {
		if (m_instance) {
			m_instance->m_sceneData = sceneData;
		}
	}
	void Renderer::end() {
		if (m_instance == nullptr) return;

		//==================== DRAW SKYBOX ====================

		Ref<Shader> shader = AssetManager::getShader(m_instance->m_SkyBoxShader);
		shader->bind();

		// Get the Camera View Matrix but without the Translation
		mat4 ViewMinusTranslation = glm::mat4(glm::mat3(m_instance->m_sceneData.view));

		// Camera stuff
		shader->SetMat4("u_Proj", m_instance->m_sceneData.proj);
		shader->SetMat4("u_View", ViewMinusTranslation);
		shader->SetCubeMap("u_skyBox", m_instance->m_skyBox->getID(0));

		// Draw Skybox
		glDepthMask(GL_FALSE);

		m_instance->m_skyBoxVAO.bind();
		m_instance->m_skyBoxVBO.bind();
		m_instance->m_skyBoxIBO.bind();
		glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, (const void*)0);
		m_instance->m_skyBoxVAO.unbind();

		glDepthMask(GL_TRUE);

		//==================== DRAW SCENE ====================

		// Get Model shader and bind
		shader = AssetManager::getShader(m_instance->m_ModelShader);
		shader->bind();

		// Camera stuff
		shader->SetMat4("u_Proj", m_instance->m_sceneData.proj);				// The Camera's Projection Matrix
		shader->SetMat4("u_View", m_instance->m_sceneData.view);				// The Camera's View Matrix
		shader->SetVec3("u_ViewPos", m_instance->m_sceneData.viewPos);			// The Camera's Position in world space
		shader->SetCubeMap("u_skyBox", m_instance->m_skyBox->getID(0));			// The SkyBox for environment mapping

		// Set the lights and stuff
		shader->SetInt("u_LightCnt", static_cast<i32>(m_instance->m_sceneData.lights.size()));

		for (i32 i = 0; i < m_instance->m_sceneData.lights.size(); i++) {
			str name = "u_Lights[" + std::to_string(i) + "]";

			shader->SetVec4(name + ".lightVector", m_instance->m_sceneData.lights[i].lightVector);

			shader->SetVec3(name + ".ambient", m_instance->m_sceneData.lights[i].ambient);
			shader->SetVec3(name + ".diffuse", m_instance->m_sceneData.lights[i].diffuse);
			shader->SetVec3(name + ".specular", m_instance->m_sceneData.lights[i].specular);

			shader->SetFloat(name + ".constant", m_instance->m_sceneData.lights[i].constant);
			shader->SetFloat(name + ".linear", m_instance->m_sceneData.lights[i].linear);
			shader->SetFloat(name + ".quadratic", m_instance->m_sceneData.lights[i].quadratic);
		}

		// go through all the draw commands
		for (auto& drawCmd : m_instance->m_drawCommands) {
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
				shader->SetFloat("u_shininess", 64.0f);		// TODO: make this part of the material

				// Draw Stuff
				glDrawElements(GL_TRIANGLES, static_cast<u32>(mesh.indices.size()), GL_UNSIGNED_INT, (const void*)0);

				// unbind OpenGL wrapers
				mesh.vao.unbind();
			}
		}

		// Clear Command Vector
		m_instance->m_drawCommands.clear();
	}

	void Renderer::submit(AssetHandle handle, const TransformComponent& transform) {
		if (m_instance) {
			m_instance->m_drawCommands.emplace_back(handle, transform);
		}
	}

} // MK