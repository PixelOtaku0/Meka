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
		m_modelShader = AssetManager::makeShader("Engine/ModelShader", { readF("Project/shaders/model.mksa") });		// This 'readF' thingy is a for now thing. Imma keep this till I have a proper project system.

		// Initialize the 'StorageBuffer' and allocate enough space for the maximum number of lights.
		m_lightSBO.create(maxLights * sizeof(LightComponent), BufferUsage::DYNAMIC);
		
	}

	void Renderer::begin() {
		
	}
	void Renderer::end(const RenderData& data) {
		if (m_instance == nullptr) return;

		glEnable(GL_DEPTH_TEST);
		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);
		glFrontFace(GL_CCW);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_DST_ALPHA);

		//==================== DRAW SCENE ====================

		// Get Model shader and bind
		Ref<Shader> shader = AssetManager::getShader(m_instance->m_modelShader);
		shader->bind();
		
		// Camera stuff
		shader->SetMat4("u_proj", data.proj);				// The Camera's Projection Matrix
		shader->SetMat4("u_view", data.view);				// The Camera's View Matrix
		shader->SetVec3("u_viewPos", data.viewPos);			// The Camera's Position in world space
		
		// Set the lights and stuff
		i32 lightCount = std::min((u32)data.lights.size(), maxLights);
		shader->SetInt("u_lightCnt", lightCount);
		m_instance->m_lightSBO.setData(data.lights.data(), lightCount * sizeof(LightComponent));
		m_instance->m_lightSBO.bindBase(0);
		
		// Dispatch all the draw commands
		for (auto& drawCmd : m_instance->m_drawCommands) {

			// Go through every mesh in the model
			for (auto& [name, mesh] : drawCmd.model->meshes) {

				// Discard incomplete geometry
				if (mesh.vertices.size() < 3) continue;
				
				// Set the Entity ID.
				shader->SetInt("u_entityID", drawCmd.id);
				shader->SetBool("u_selected", drawCmd.selected);

				// Set Transform.
				mat4 u_Model = glm::translate(mat4(1.0f), drawCmd.transform.position) * glm::toMat4(drawCmd.transform.orientation) * glm::scale(mat4(1.0f), drawCmd.transform.scale);
				shader->SetMat4("u_Model", u_Model);

				// Set Material
				Ref<Material> material = AssetManager::getMaterial(mesh.material);
				shader->SetTexture("u_diffuse", AssetManager::getTexture(material->getDiffuse())->getID(), 0);
				shader->SetTexture("u_specular", AssetManager::getTexture(material->getSpecular())->getID(), 1);
				shader->SetFloat("u_shininess", material->getShininess());
				
				// Draw the mesh
				mesh.vao.bind();
				glDrawElements(GL_TRIANGLES, static_cast<u32>(mesh.indices.size()), GL_UNSIGNED_INT, (const void*)0);
				mesh.vao.unbind();
			}
		}

		// Clear Command Vector
		m_instance->m_drawCommands.clear();
	}

	void Renderer::submit(u32 id, AssetHandle handle, const TransformComponent& transform, bool selected) {
		if (!m_instance) return;

		Ref<Model> model = AssetManager::getModel(handle);
		if (model) m_instance->m_drawCommands.emplace_back(id, model, transform, selected);
	}

	void Renderer::clear() {
		// I don't even remember why I put this here.
	}

} // MK