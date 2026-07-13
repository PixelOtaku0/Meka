#include <renderer.hpp>
#include <shader.hpp>
#include <texture.hpp>
#include <glad/glad.h>

// TODO: Revise the entire pipeline and have it change state as few times as possible per frame. I could swear, I'd be kicked by graphics programmers everywhere if I were to show this to anyone.
// TODO: Once I have Compute shaders, Implement a OctMap thingy to replace the cubemaps
// TODO: Once I have Compute shaders, Implement a super simple forward++ renderer
// TODO: Add a decal renderer for in game UI, particles, with batch rendering.

namespace MK {

	// DrawCmd
	DrawCmd::DrawCmd(u32 id, AssetHandle handle, const TransformComponent& transform, bool selected)
		: id(id), selected(selected), handle(handle), transform(transform) {}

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
		m_ModelShader = AssetManager::makeShader("Engine/ModelShader", { readF("Project/shaders/model.mksa") });		// This 'readF' thingy is a for now thing. Imma keep this till I have a proper project system.
		m_SkyBoxShader = AssetManager::makeShader("Engine/SkyBoxShader", { readF("Project/shaders/skybox.mksa") });
		m_GridShader = AssetManager::makeShader("Engine/GridShader", { readF("Project/shaders/grid.mksa") });


		// cube vertices and indices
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

		VertexLayout skyBoxLayout = {};
		skyBoxLayout.attributes = {
			{ 0, AttributeType::FLOAT3, false, 0 }
		};

		m_skyBoxVBO.create(cubeVerts, sizeof(cubeVerts));
		m_skyBoxVAO.setVertexBuffer(0, m_skyBoxVBO, skyBoxLayout);

		m_skyBoxIBO.create(cubeIndices, sizeof(cubeIndices));
		m_skyBoxVAO.setIndexBuffer(m_skyBoxIBO);

		m_skyBoxVAO.unbind();



		// plane vertices and indices
		f32 planeVerts[] = {
			-1.0,  0.0, -1.0,
			 1.0,  0.0, -1.0,
			 1.0,  0.0,  1.0,
			-1.0,  0.0,  1.0,
		};
		u32 planeIndices[] = {
			1, 0, 2,
			2, 0, 3,
		};

		m_gridVAO.bind();

		VertexLayout gridLayout = {};
		gridLayout.attributes = {
			{ 0, AttributeType::FLOAT3, false, 0 }
		};

		m_gridVBO.create(planeVerts, sizeof(planeVerts));
		m_gridVAO.setVertexBuffer(0, m_skyBoxVBO, gridLayout);

		m_gridIBO.create(planeIndices, sizeof(planeIndices));
		m_gridVAO.setIndexBuffer(m_skyBoxIBO);

		m_gridVAO.unbind();

	}

	void Renderer::begin(const RenderScene& sceneData) {
		if (m_instance) {
			m_instance->m_sceneData = sceneData;
		}
	}
	void Renderer::end() {
		if (m_instance == nullptr) return;

		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LEQUAL);
		glDepthMask(GL_TRUE);
		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);
		glFrontFace(GL_CCW);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_DST_ALPHA); 

		//==================== DRAW SKYBOX ====================

		Ref<Shader> shader = AssetManager::getShader(m_instance->m_SkyBoxShader);

		shader->bind();

		// Get the Camera View Matrix but without the Translation
		mat4 ViewMinusTranslation = glm::mat4(glm::mat3(m_instance->m_sceneData.view));

		// Camera stuff
		shader->SetMat4("u_Proj", m_instance->m_sceneData.proj);
		shader->SetMat4("u_View", ViewMinusTranslation);
		shader->SetVec3("u_ViewPos", m_instance->m_sceneData.viewPos);			// The Camera's Position in world space

		// Draw Skybox
		glDepthMask(GL_FALSE);
		m_instance->m_skyBoxVAO.bind();
		glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, (const void*)0);
		m_instance->m_skyBoxVAO.unbind();
		glDepthMask(GL_TRUE);
		
		//==================== DRAW SKYBOX ====================

		shader = AssetManager::getShader(m_instance->m_GridShader);
		shader->bind();

		// Camera stuff
		shader->SetMat4("u_Proj", m_instance->m_sceneData.proj);
		shader->SetMat4("u_View", ViewMinusTranslation);

		glDisable(GL_CULL_FACE);
		m_instance->m_gridVAO.bind();
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (const void*)0);
		m_instance->m_gridVAO.unbind();
		glEnable(GL_CULL_FACE);

		//==================== DRAW SCENE ====================

		// Get Model shader and bind
		shader = AssetManager::getShader(m_instance->m_ModelShader);
		shader->bind();

		// Camera stuff
		shader->SetMat4("u_Proj", m_instance->m_sceneData.proj);				// The Camera's Projection Matrix
		shader->SetMat4("u_View", m_instance->m_sceneData.view);				// The Camera's View Matrix
		shader->SetVec3("u_ViewPos", m_instance->m_sceneData.viewPos);			// The Camera's Position in world space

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
			if (!drawCmd.handle) continue;

			Ref<Model> model = AssetManager::getModel(drawCmd.handle);

			for (auto& [name, mesh] : model->meshes) {

				// don't draw if there's not enough geometry to work with.
				if (mesh.vertices.size() < 3) continue;

				// bind OpenGL wrappers
				mesh.vao.bind();

				// Set the Entity ID.
				shader->SetInt("u_entityID", drawCmd.id);			// TODO: instead of just sending the entityID, also send the model index and some other flags. I think I could do this through bit packing.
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
				glDrawArrays(GL_TRIANGLES, 0, static_cast<u32>(mesh.vertices.size()));		// TODO: go back to using 'glDrawElements' or even 'glDrawElementsInstanced' for the same model.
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
		// I don't even remember why I put this here.
	}

} // MK