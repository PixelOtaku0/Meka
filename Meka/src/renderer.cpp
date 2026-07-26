#include <renderer.hpp>
#include <shader.hpp>
#include <texture.hpp>
#include <glad/glad.h>

// TODO: Start working on a simple forward+ renderer.
// TODO: Start sorting the stuff based on their material, texture, and shader.
// TODO: Split all the rendering into passes.
// TODO: Add a decal thingy for particles and 3D in-game UI.

namespace MK {

	// DrawCmd
	DrawCmd::DrawCmd(u32 id, Ref<Model> model, const TransformComponent& transform, bool selected) : id(id), selected(selected), model(model), transform(transform) {}

	// Renderer

	// Initialize the global renderer instance.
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
		
		// Load Shaders
		modelShader = AssetManager::makeShader("Engine/ModelShader", { readF("Project/shaders/model.mksa") });		// This 'readF' thingy is a for now thing. Imma keep this till I have a proper project system.

		// Initialize the 'StorageBuffer' and allocate enough space for the maximum number of lights.
		lightSBO.create(maxLightCount * sizeof(LightComponent), BufferUsage::DYNAMIC);
		
	}

	void Renderer::begin(mat4 proj, mat4 view, vec3 eye) {
		if (m_instance == nullptr) return;

		m_instance->eye = eye;
		m_instance->proj = proj;
		m_instance->view = view;
	}
	void Renderer::end() {
		if (m_instance == nullptr) return;

		glEnable(GL_DEPTH_TEST);
		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);
		glFrontFace(GL_CCW);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_DST_ALPHA);

		//==================== DRAW SCENE ====================

		// Get Model shader and bind
		Ref<Shader> shader = AssetManager::getShader(m_instance->modelShader);
		shader->bind();
		
		// Camera stuff
		shader->SetMat4("P", m_instance->proj);					// The Camera's Projection Matrix
		shader->SetMat4("V", m_instance->view);					// The Camera's View Matrix
		shader->SetVec3("u_eye", m_instance->eye);				// The Camera's Position in world space
		
		// Set the lights and stuff
		shader->SetInt("u_lightCnt", m_instance->lightCount);
		m_instance->lightSBO.setData(m_instance->lights.data(), m_instance->lightCount * sizeof(LightComponent));
		m_instance->lightSBO.bindBase(0);
		
		// Dispatch all the draw commands
		for (auto& drawCmd : m_instance->drawCommands) {

			// Go through every mesh in the model
			for (auto& [name, mesh] : drawCmd.model->meshes) {

				// Discard incomplete geometry
				if (mesh.vertices.size() < 3) continue;
				
				// Set the Entity ID.
				shader->SetUInt("u_entityID", drawCmd.id);
				shader->SetBool("u_selected", drawCmd.selected);

				// Set Transform.
				mat4 transform = glm::translate(mat4(1.0f), drawCmd.transform.position) * glm::toMat4(drawCmd.transform.orientation) * glm::scale(mat4(1.0f), drawCmd.transform.scale);
				shader->SetMat4("M", transform);

				// Set Material
				Ref<Material> material = AssetManager::getMaterial(mesh.material);
				
				shader->SetTexture("u_ambient",			AssetManager::getTexture(material->ambientTexture)->getID(),		0);
				shader->SetTexture("u_emissive",		AssetManager::getTexture(material->emissiveTexture)->getID(),		1);
				shader->SetTexture("u_diffuse",			AssetManager::getTexture(material->diffuseTexture)->getID(),		2);
				shader->SetTexture("u_specular",		AssetManager::getTexture(material->specularTexture)->getID(),		3);
				shader->SetTexture("u_specularPower",	AssetManager::getTexture(material->specularPowerTexture)->getID(),	4);
				shader->SetTexture("u_normal",			AssetManager::getTexture(material->normalTexture)->getID(),			5);
				shader->SetTexture("u_bump",			AssetManager::getTexture(material->bumpTexture)->getID(),			6);
				shader->SetTexture("u_opacity",			AssetManager::getTexture(material->opacityTexture)->getID(),		7);
				
				// Draw the mesh
				mesh.vao.bind();
				glDrawElements(GL_TRIANGLES, static_cast<u32>(mesh.indices.size()), GL_UNSIGNED_INT, (const void*)0);
				mesh.vao.unbind();
			}
		}

		// Clear Command Vector
		m_instance->drawCommands.clear();
	}
	void Renderer::submitLight(Entity e) {
		if (!m_instance || (m_instance->lightCount >= maxLightCount) || !e.HasComponent<LightComponent>()) return;

		// Get the Light's information
		auto& light					= e.GetComponent<LightComponent>();
		auto& transform				= e.GetComponent<TransformComponent>();

		// Create a new GPULight
		GPULight gpuLight = {};
		gpuLight.type				= light.type;
		gpuLight.enabled			= light.enabled;
		gpuLight.spotLightAngle		= light.spotLightAngle;
		gpuLight.range				= light.range;
		gpuLight.intensity			= light.intensity;	
		gpuLight.color				= light.color;

		gpuLight.positionWS			= vec4(transform.position, 1.0f);
		gpuLight.directionWS		= vec4(glm::normalize(transform.orientation * vec3(0.0f, 0.0f, -1.0f)), 0.0f);
		gpuLight.positionVS			= m_instance->proj * m_instance->view * vec4(vec3(gpuLight.positionWS), 1.0f);
		gpuLight.directionVS		= m_instance->proj * m_instance->view * vec4(vec3(gpuLight.directionWS), 1.0f);

		// Push it into the lights array
		m_instance->lights[m_instance->lightCount++] = gpuLight;
	}
	void Renderer::submitModel(Entity e, bool selected) {
		if (!m_instance || !e.HasComponent<ModelComponent>()) return;

		// Get the Model's information
		auto& model					= e.GetComponent<ModelComponent>();
		auto& transform				= e.GetComponent<TransformComponent>();

		Ref<Model> refModel = AssetManager::getModel(model.handle);
		if (!refModel) return;
		
		DrawCmd cmd = {};
		cmd.id = (u32)e;
		cmd.model = refModel;
		cmd.transform = transform;
		cmd.selected = selected;

		m_instance->drawCommands.push_back(cmd);
	}

} // MK