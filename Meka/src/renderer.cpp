#include <renderer.hpp>
#include <shader.hpp>
#include <texture.hpp>
#include <glad/glad.h>

namespace MK {

	// DrawCmd
	DrawCmd::DrawCmd(u32 id, AssetHandle handle, const TransformComponent& transform, bool selected) : id(id), selected(selected), handle(handle), transform(transform) {}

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
			layout (location = 3) in vec2 aBary;

			layout (location = 0) out vec3 FragPos;
			layout (location = 1) out vec3 Norm;
			layout (location = 2) out vec2 UV;
			layout (location = 3) out vec3 BarycentricCoord;
			layout (location = 4) out float Selected;

			uniform mat4 u_View;
			uniform mat4 u_Proj;
			uniform mat4 u_Model;

			vec3 BarycentricCoords[3] = vec3[](
				vec3(1.0, 0.0, 0.0),
				vec3(0.0, 1.0, 0.0),
				vec3(0.0, 0.0, 1.0)
			);

			void main() {
				gl_Position = u_Proj * u_View * u_Model * vec4(aPos, 1.0);
				FragPos = vec3(u_Model * vec4(aPos, 1.0));
				Norm = mat3(transpose(inverse(u_Model))) * aNorm;
				UV = aUV;
				BarycentricCoord = BarycentricCoords[int(aBary.x)];
				Selected = float(int(aBary.y));
			}
		)";
		shaderCreateConfig0.fragSrc = R"(
			#version 430 core
		
			layout (location = 0) in vec3 FragPos;
			layout (location = 1) in vec3 Norm;
			layout (location = 2) in vec2 UV;
			layout (location = 3) in vec3 BarycentricCoord;

			layout (location = 0) out vec4 fragCol;
			layout (location = 1) out uint entityId;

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

			// entity stuff
			uniform uint u_entityID;
			uniform bool u_selected;


			// compute light contribution of a single light.		
			vec3 computeLighting(Light light, vec3 normal, vec3 viewDir, vec3 diffuse, vec3 specular);
			vec3 computeEnvironmentLighting(vec3 normal, vec3 indicence);


			void main() {

				vec3 normal = normalize(Norm);
				vec3 viewDir = normalize(u_ViewPos - FragPos);

				vec3 diffuse = texture(u_diffuse, UV).rgb;
				vec3 specular = texture(u_specular, UV).rgb;
				vec3 outColor = vec3(0.0);

				// Lighting from the environment (skyBox) with fresnel.
				float fresnel = pow(1.0 - max(dot(viewDir, normal), 0.0), 5.0);
				outColor += computeEnvironmentLighting(normal, -viewDir) * fresnel * 0.3;

				// Lighting from the lights
				for (int i = 0; i < u_LightCnt; i++) {
					outColor += computeLighting(u_Lights[i], normal, viewDir, diffuse, specular);
				}

				// outline
				float edgeWidth = 1.5 * int(u_selected);
				vec3 d = fwidth(BarycentricCoord);
				vec3 a3 = smoothstep(vec3(0.0), d * edgeWidth, BarycentricCoord);
				float edgeFactor = min(min(a3.x, a3.y), a3.z);
				vec3 edgeColor = vec3(0.0, 1.0, 1.0);

				// output
				fragCol = vec4(mix(edgeColor, outColor, edgeFactor), 1.0);
				entityId = u_entityID;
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
				// vec3 halfwayDir = normalize(lightDir + viewDir);

				vec3 a = 0.1 * diffuse * light.ambient;
				vec3 d = 1.0 * diffuse * max(dot(normal, lightDir), 0.0) * light.diffuse;
				vec3 s = 1.0 * specular * pow(max(dot(viewDir, reflectDir), 0.0), u_shininess) * light.specular;

				return (a + d + s) * attenuation;
			}

			vec3 computeEnvironmentLighting(vec3 normal, vec3 incident) {
				return texture(u_skyBox, reflect(incident, normal)).rgb;
			}
		)";
		m_ModelShader = AssetManager::makeShader("ModelShader", shaderCreateConfig0);



		// Make SkyBox Shader
		ShaderCreateConfig shaderCreateConfig1 = {};

		shaderCreateConfig1.vertSrc = R"(
			#version 430 core

			layout (location = 0) in vec3 aPos;
			layout (location = 0) out vec3 Dir;

			uniform mat4 u_View;
			uniform mat4 u_Proj;

			void main() {
				Dir = aPos;
				vec4 TransformedPosition = u_Proj * u_View * vec4(aPos, 1.0);
				gl_Position = TransformedPosition.xyww;
			}
		)";

		shaderCreateConfig1.fragSrc = R"(
			#version 430 core
		
			layout (location = 0) in vec3 Dir;
			layout (location = 0) out vec4 fragCol;

			uniform samplerCube u_skyBox;
			uniform sampler2D u_SkyboxTexture;

			vec2 encode(vec3 n) {
				n.xy /= (abs(n.x) + abs(n.y) + abs(n.z));
				if (n.z < 0.0) {
					vec2 old_n = n.xy;
					n.xy = (1.0 - abs(old_n.yx)) * vec2(old_n.x >= 0.0 ? 1.0 : -1.0, old_n.y >= 0.0 ? 1.0 : -1.0);
				}
				return n.xy;
			}

			vec3 decode(vec2 uv) {
				vec3 n = vec3(uv.x, uv.y, 1.0 - abs(uv.x) - abs(uv.y));
				float t = max(-n.z, 0.0);
				n.x += n.x >= 0.0 ? -t : t;
				n.y += n.y >= 0.0 ? -t : t;
				return normalize(n);
			}

			void main() {
				fragCol = texture(u_skyBox, Dir);
			}
		)";
		m_SkyBoxShader = AssetManager::makeShader("SkyBoxShader", shaderCreateConfig1);



		// Cube vertices
		f32 cubeVerts[] = {

			-0.5, -0.5, 0.5,
			-0.5, 0.5, 0.5,
			-0.5, 0.5, -0.5,
			-0.5, -0.5, -0.5,

			-0.5, -0.5, -0.5,
			-0.5, 0.5, -0.5,
			0.5, 0.5, -0.5,
			0.5, -0.5, -0.5,

			0.5, -0.5, -0.5,
			0.5, 0.5, -0.5,
			0.5, 0.5, 0.5,
			0.5, -0.5, 0.5,

			0.5, -0.5, 0.5,
			0.5, 0.5, 0.5,
			-0.5, 0.5, 0.5,
			-0.5, -0.5, 0.5,

			-0.5, -0.5, -0.5,
			0.5, -0.5, -0.5,
			0.5, -0.5, 0.5,
			-0.5, -0.5, 0.5,

			0.5, 0.5, -0.5,
			-0.5, 0.5, -0.5,
			-0.5, 0.5, 0.5,
			0.5, 0.5, 0.5,
		};

		// Cube indices
		u32 cubeIndices[] = {

			1, 0, 2,
			2, 0, 3,

			5, 4, 6,
			6, 4, 7,

			9, 8, 10,
			10, 8, 11,

			13, 12, 14,
			14, 12, 15,

			17, 16, 18,
			18, 16, 19,

			21, 20, 22,
			22, 20, 23,
		};


		m_skyBoxVAO.bind();

		m_skyBoxVBO.bind();
		m_skyBoxVBO.setData(cubeVerts, sizeof(cubeVerts));
		m_skyBoxVBO.setLayout({ AttribType::FLOAT3 });

		m_skyBoxIBO.bind();
		m_skyBoxIBO.setData(cubeIndices, sizeof(cubeIndices));

		m_skyBoxVAO.bind();


		TextureSettings textureSettings0 = {};
		textureSettings0.MIN_FILTER = TextureMinFilter::LINEAR;
		textureSettings0.MAG_FILTER = TextureMagFilter::LINEAR;

		CubeMapLoadConfig cubeMapLoadConfig0 = {};
		cubeMapLoadConfig0.Width = 64;
		cubeMapLoadConfig0.Height = 64;
		cubeMapLoadConfig0.Channels = TextureFormat::RGBA;
		cubeMapLoadConfig0.imagePaths = {
			"assets/images/skyBox0/00.png", "assets/images/skyBox0/01.png",
			"assets/images/skyBox0/02.png", "assets/images/skyBox0/03.png",
			"assets/images/skyBox0/04.png", "assets/images/skyBox0/05.png"
		};

		m_skyBox = CubeMap::Load(cubeMapLoadConfig0, textureSettings0);

		TextureSettings textureSettings1 = {};
		textureSettings1.MIN_FILTER = TextureMinFilter::NEAREST;
		textureSettings1.MAG_FILTER = TextureMagFilter::NEAREST;

		TextureLoadConfig textureLoadConfig1 = {};
		textureLoadConfig1.imagePath = "assets/images/skybox1.png";
		textureLoadConfig1.type = TextureLoadType::DISK;

		m_SkyboxTexture = AssetManager::loadTexture("assets/images/skybox1.png", textureLoadConfig1, textureSettings1);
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
		Ref<Texture> SkyboxTexture = AssetManager::getTexture(m_instance->m_SkyboxTexture);

		shader->bind();

		// Get the Camera View Matrix but without the Translation
		mat4 ViewMinusTranslation = glm::mat4(glm::mat3(m_instance->m_sceneData.view));

		// Camera stuff
		shader->SetMat4("u_Proj", m_instance->m_sceneData.proj);
		shader->SetMat4("u_View", ViewMinusTranslation);
		shader->SetCubeMap("u_skyBox", m_instance->m_skyBox->getID(0));
		shader->SetTexture("u_SkyboxTexture", SkyboxTexture->getID(), 0);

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

			for (auto& [name, mesh] : model->meshes) {

				// don't draw if there's not enough geometry to work with.
				if (mesh.vertices.size() < 3) continue;

				// bind OpenGL wrappers
				mesh.vao.bind();
				mesh.vbo.bind();

				// Set the Entity ID.
				shader->SetInt("u_entityID", drawCmd.id);
				shader->SetBool("u_selected", drawCmd.selected);

				// Set Transform.
				mat4 u_Model = glm::translate(mat4(1.0f), drawCmd.transform.position) * glm::toMat4(drawCmd.transform.orientation) * glm::scale(mat4(1.0f), drawCmd.transform.scale);
				shader->SetMat4("u_Model", u_Model);

				// TODO: sort objects based on the material and the shader later to avoid constant state changes.
				Ref<Material> material = AssetManager::getMaterial(mesh.material);
				shader->SetTexture("u_diffuse", AssetManager::getTexture(material->getDiffuse())->getID(), 0);
				shader->SetTexture("u_specular", AssetManager::getTexture(material->getSpecular())->getID(), 1);
				shader->SetFloat("u_shininess", material->getShininess());

				// Draw Stuff
				glDrawArrays(GL_TRIANGLES, 0, static_cast<u32>(mesh.vertices.size()));
				// glDrawElements(GL_TRIANGLES, static_cast<u32>(mesh.indices.size()), GL_UNSIGNED_INT, (const void*)0);

				// unbind OpenGL wrapers
				mesh.vao.unbind();
			}
		}

		// Clear Command Vector
		m_instance->m_drawCommands.clear();
	}

	void Renderer::submit(u32 id, AssetHandle handle, const TransformComponent& transform, bool selected) {
		if (m_instance) {
			m_instance->m_drawCommands.emplace_back(id, handle, transform, selected);
		}
	}

	void Renderer::clear() {

	}

} // MK