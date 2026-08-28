#include <systems/renderer.hpp>
#include <systems/window.hpp>
#include <systems/input.hpp>
#include <systems/times.hpp>
#include <shader.hpp>
#include <texture.hpp>
#include <glad/glad.h>
#include <utils.hpp>

// TODO: Start working on a simple forward+ renderer.
// TODO: Start sorting the stuff based on their material, texture, and shader.
// TODO: Split all the rendering into passes.
// TODO: Add a decal thingy for particles and 3D in-game UI.

namespace mk {

	// DrawCmd
	DrawCmd::DrawCmd(u32 id, Ref<Model> model, const TransformComponent& transform, bool selected) : id(id), selected(selected), model(model), transform(transform) {}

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
		modelShader = AssetManager::makeShader("Engine/ModelShader", { readF("Project/shaders/G.mksa") });			// This 'readF' thingy is a for now thing. Imma keep this till I have a proper project system.
		lightingShader = AssetManager::makeShader("Engine/LightingShader", { readF("Project/shaders/L.mksa") });	// This 'readF' thingy is a for now thing. Imma keep this till I have a proper project system
		bloomShader = AssetManager::makeShader("Engine/ModelShader", { readF("Project/shaders/PP.mksa") });
		finalizeShader = AssetManager::makeShader("Engine/ModelShader", { readF("Project/shaders/F.mksa") });

		// Create Fullscreen Quad Mesh
		{
			std::vector<f32> vertices {
				 1.0f, -1.0f,		1.0f, 0.0f,
				 1.0f,  1.0f,		1.0f, 1.0f,
				-1.0f,  1.0f,		0.0f, 1.0f,
				-1.0f, -1.0f,		0.0f, 0.0f,
			};
			std::vector<u32> indices = {
				0, 1, 2,
				2, 3, 0
			};
			
			QuadVAO.bind();
	
			VertexLayout layout = {};
			layout.attributes = {
				{ 0, AttributeType::FLOAT2, false, 0 },
				{ 1, AttributeType::FLOAT2, false, 8 }
			};
	
			QuadVBO.create(vertices.data(), vertices.size() * sizeof(f32));
			QuadVAO.setVertexBuffer(0, QuadVBO, layout);
	
			QuadIBO.create(indices.data(), indices.size() * sizeof(u32));
			QuadVAO.setIndexBuffer(QuadIBO);
		}
		
		// Initialize the Light Storage Buffer Object and Allocate space for the maximum number of lights in GPU memory
		lightSBO.create(maxLightCount * sizeof(GPULight), BufferUsage::DYNAMIC);

		// Configure framebuffers
		{
			FrameBufferCreateConfig fbcc0 = {};
			fbcc0.depthTexture = true;
			fbcc0.depthAttachment = TextureFormat::D32;
			fbcc0.colorAttachments = {
				TextureFormat::RGBA16F,		// Light Accumulation
				TextureFormat::RGBA,		// Diffuse
				TextureFormat::RGBA,		// Specular
				TextureFormat::RGBA16F,		// Normal
				TextureFormat::R32UI		// Entity ID
			};
			gBuffer.setData(fbcc0);
			
			FrameBufferCreateConfig fbcc1 = {};
			fbcc1.colorAttachments = {
				TextureFormat::RGBA16F,		// Lighting
				TextureFormat::RGBA16F,		// Bright Light
			};
			lBuffer.setData(fbcc1);
			
			FrameBufferCreateConfig fbcc2 = {};
			fbcc2.colorAttachments = {
				TextureFormat::RGBA16F,		// Color
			};
			pingpongBuffer[0].setData(fbcc2);
			pingpongBuffer[1].setData(fbcc2);
			
			FrameBufferCreateConfig fbcc3 = {};
			fbcc3.colorAttachments = {
				TextureFormat::RGBA,		// Color
			};
			outBuffer.setData(fbcc3);
		}
	}
	

	void Renderer::GeometryPass() {
		Times::makeProfile("Geometry Pass");
		
		// Bind Geometry Buffer
		gBuffer.bind();

		// Clear Color Attachments
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Clear Entity ID Buffer with the InvalidEntityID
		GLuint v = 0xffffffffU;
		glClearTexImage(gBuffer.getColorAttachmentID(4), 0, GL_RED_INTEGER, GL_UNSIGNED_INT, &v);

		// Get Geometry Shader then Bind
		Ref<Shader> shader = AssetManager::getShader(modelShader);
		shader->bind();
		
		// Set the Projection Matrix and View Matrix Uniforms
		shader->SetMat4("P", proj);
		shader->SetMat4("V", view);
		
		// Iterate over all the Draw Commands
		for (auto& drawCmd : drawCommands) {

			// Iterate over all the Meshes in the Draw Command
			for (auto& [name, mesh] : drawCmd.model->meshes) {

				// Discard incomplete geometry
				if (mesh.indices.size() < 3) continue;
				
				// Set the Entity ID and Selected Uniforms
				shader->SetUInt("u_entityID", drawCmd.id);
				shader->SetBool("u_selected", drawCmd.selected);

				// Set the Model Matrix Uniform
				mat4 transform = glm::translate(mat4(1.0f), drawCmd.transform.position) * glm::toMat4(drawCmd.transform.orientation) * glm::scale(mat4(1.0f), drawCmd.transform.scale);
				shader->SetMat4("M", transform);

				// Set the Material Uniform
				Ref<Material> material = AssetManager::getMaterial(mesh.material);
				AssetHandle defaultTexture = AssetManager::getDefaultTexture();

				shader->SetFloat("mat.reflectance",				material->reflectance);
				shader->SetFloat("mat.opacity",					material->opacity);
				shader->SetFloat("mat.specularPower",			material->specularPower);
				shader->SetFloat("mat.IOR",						material->IOR);
				
				shader->SetFloat("mat.bumpIntensity",			material->bumpIntensity);
				shader->SetFloat("mat.specularScale",			material->specularScale);
				shader->SetFloat("mat.alphaThreshold",			material->alphaThreshold);

				shader->SetBool("mat.hasAmbientTexture",		static_cast<bool>(defaultTexture != material->ambientTexture));
				shader->SetBool("mat.hasEmissiveTexture",		static_cast<bool>(defaultTexture != material->emissiveTexture));
				shader->SetBool("mat.hasDiffuseTexture",		static_cast<bool>(defaultTexture != material->diffuseTexture));
				shader->SetBool("mat.hasSpecularTexture",		static_cast<bool>(defaultTexture != material->specularTexture));
				shader->SetBool("mat.hasSpecularPowerTexture",	static_cast<bool>(defaultTexture != material->specularPowerTexture));
				shader->SetBool("mat.hasNormalTexture",			static_cast<bool>(defaultTexture != material->normalTexture));
				shader->SetBool("mat.hasBumpTexture",			static_cast<bool>(defaultTexture != material->bumpTexture));
				shader->SetBool("mat.hasOpacityTexture",		static_cast<bool>(defaultTexture != material->opacityTexture));
				
				shader->SetTexture("mat.ambientTexture",		AssetManager::getTexture(material->ambientTexture)->getID(),		0);
				shader->SetTexture("mat.emissiveTexture",		AssetManager::getTexture(material->emissiveTexture)->getID(),		1);
				shader->SetTexture("mat.diffuseTexture",		AssetManager::getTexture(material->diffuseTexture)->getID(),		2);
				shader->SetTexture("mat.specularTexture",		AssetManager::getTexture(material->specularTexture)->getID(),		3);
				shader->SetTexture("mat.specularPowerTexture",	AssetManager::getTexture(material->specularPowerTexture)->getID(),	4);

				shader->SetTexture("mat.normalTexture",			AssetManager::getTexture(material->normalTexture)->getID(),			5);
				shader->SetTexture("mat.bumpTexture",			AssetManager::getTexture(material->bumpTexture)->getID(),			6);
				shader->SetTexture("mat.opacityTexture",		AssetManager::getTexture(material->opacityTexture)->getID(),		7);

				shader->SetVec4("mat.ambientColor",				material->ambientColor);
				shader->SetVec4("mat.emissiveColor",			material->emissiveColor);
				shader->SetVec4("mat.diffuseColor",				material->diffuseColor);
				shader->SetVec4("mat.specularColor",			material->specularColor);
				
				// Draw Mesh
				mesh.vao.bind();
				glDrawElements(GL_TRIANGLES, static_cast<u32>(mesh.indices.size()), GL_UNSIGNED_INT, (const void*)0);
				mesh.vao.unbind();
			}
		}

		// Clear Command Vector
		drawCommands.clear();
		
		// Unbind the Geometry Buffer
		gBuffer.unbind();

	}
	void Renderer::LightingPass() {
		Times::makeProfile("Lighting Pass");
		
		// Bind Lighting Buffer
		lBuffer.bind();

		// Clear Color Attachments
		glClearColor(0.0, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		// Get Lighting Shader then Bind
		Ref<Shader> shader = AssetManager::getShader(lightingShader);
		shader->bind();
		
		// Set Uniforms
		shader->SetMat4("InvP", glm::inverse(proj));
		shader->SetFloat("u_near", near);
		shader->SetFloat("u_far", far);
		shader->SetInt("u_lightCnt", lightCount);

		// Upload Light data then Bind Light Storage Buffer Object
		lightSBO.setData(lights.data(), lightCount * sizeof(GPULight));
		lightSBO.bindBase(0);

		// Bind Samplers
		shader->SetTexture("gLightAccum",	gBuffer.getColorAttachmentID(0),	0);
		shader->SetTexture("gDiffuse",		gBuffer.getColorAttachmentID(1),	1);
		shader->SetTexture("gSpecular",		gBuffer.getColorAttachmentID(2),	2);
		shader->SetTexture("gNormal",		gBuffer.getColorAttachmentID(3),	3);
		shader->SetTexture("gDepth",		gBuffer.getDepthAttachemntID(),		4);
				
		// Draw Fullscreen Quad
		QuadVAO.bind();
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (const void*)0);
		QuadVAO.unbind();
		
		// Rest LightCount
		lightCount = 0;
		
		// Unbind the Lighting Buffer
		lBuffer.unbind();

	}
	void Renderer::TransparentPass() {

	}
	void Renderer::PostProcessPass() {


		// ============================== BLOOM ==============================
		{
			
			Times::makeProfile("Post Process Pass - BLOOM");

			bool firstIteration = true;
			constexpr u32 amount = 5;
			
			// Get Geometry Shader then Bind
			Ref<Shader> shader = AssetManager::getShader(bloomShader);
			shader->bind();
			
			for (u32 i = 0; i < amount; i++) {
			
				// Bind Ping-Pong Buffer (HORIZONTAL)
				pingpongBuffer[1].bind();

				// Clear Color Attachments (if this is the first iteration)
				if (firstIteration) {
					glClearColor(0.0, 0.0f, 0.0f, 1.0f);
					glClear(GL_COLOR_BUFFER_BIT);
				}

				// Set Horizontal Uniform to True
				shader->SetBool("u_horizontal", true);

				// Bind Sampler (use the Lighting Buffer's bright color texture if this is the first iteration, otherwise use the vertical ping-pong's texture)
				shader->SetTexture("u_image", firstIteration ? lBuffer.getColorAttachmentID(1) : pingpongBuffer[0].getColorAttachmentID(0), 0);

				// Draw Fullscreen Quad
				QuadVAO.bind();
				glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (const void*)0);
				QuadVAO.unbind();
				
				// Unbind Ping-Pong Buffer (HORIZONTAL)
				pingpongBuffer[1].unbind();



				// Bind Ping-Pong Buffer (VERTICAL)
				pingpongBuffer[0].bind();

				// Clear Color Attachments (if this is the first iteration)
				if (firstIteration) {
					glClearColor(0.0, 0.0f, 0.0f, 1.0f);
					glClear(GL_COLOR_BUFFER_BIT);
				}

				// Set Horizontal Uniform to False
				shader->SetBool("u_horizontal", false);

				// Bind Sampler (use the horizontal ping-pong's texture)
				shader->SetTexture("u_image", pingpongBuffer[1].getColorAttachmentID(0), 0);
				
				// Draw Fullscreen Quad
				QuadVAO.bind();
				glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (const void*)0);
				QuadVAO.unbind();
				
				// Unind Ping-Pong Buffer (VERTICAL)
				pingpongBuffer[0].unbind();
				


				// Update The "firstIteration" Flag
				if (firstIteration) firstIteration = false;

			}

		}
		

		// ============================== FINALIZE ==============================
		{
			Times::makeProfile("Post Process Pass - OUT");

			// Bind Output Buffer
			outBuffer.bind();

			glClearColor(0.0, 0.0f, 0.0f, 1.0f);
			glClear(GL_COLOR_BUFFER_BIT);
			
			// Get Geometry Shader then Bind
			Ref<Shader> shader = AssetManager::getShader(bloomShader);
			shader->bind();

			// Set Uniforms
			shader->SetFloat("u_exposure", 1.0f);
			shader->SetFloat("u_gamma", 2.2f);

			// Bind Samplers
			shader->SetTexture("u_hdr", lBuffer.getColorAttachmentID(0), 0);
			shader->SetTexture("u_bloom", pingpongBuffer[1].getColorAttachmentID(0), 1);

			// Draw Fullscreen Quad
			QuadVAO.bind();
			glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (const void*)0);
			QuadVAO.unbind();
				
			// Unbind Output Buffer
			outBuffer.unbind();

		}

	}

	void Renderer::begin(const FrameData& data) {
		if (m_instance == nullptr) return;

		// Store FrameData
		m_instance->near		= data.near;
		m_instance->far			= data.far;
		m_instance->eye			= data.eye;
		m_instance->proj		= data.proj;
		m_instance->view		= data.view;
		m_instance->minBound	= data.minBound;
		m_instance->maxBound	= data.maxBound;

		// Bind FrameBuffer
		m_instance->resetSize = Window::getViewportSize();

		ivec2 boundSize = ivec2( data.maxBound.x - data.minBound.x, data.maxBound.y - data.minBound.y );

		if ((m_instance->gBuffer.getWidth() != boundSize.x || m_instance->gBuffer.getHeight() != boundSize.y) && boundSize.x > 0.0f && boundSize.y > 0.0f) {
			m_instance->gBuffer.resize(boundSize.x, boundSize.y);
		}
		if ((m_instance->lBuffer.getWidth() != boundSize.x || m_instance->lBuffer.getHeight() != boundSize.y) && boundSize.x > 0.0f && boundSize.y > 0.0f) {
			m_instance->lBuffer.resize(boundSize.x, boundSize.y);
		}
		if ((m_instance->pingpongBuffer[0].getWidth() != boundSize.x || m_instance->pingpongBuffer[0].getHeight() != boundSize.y) && boundSize.x > 0.0f && boundSize.y > 0.0f) {
			m_instance->pingpongBuffer[0].resize(boundSize.x, boundSize.y);
		}
		if ((m_instance->pingpongBuffer[1].getWidth() != boundSize.x || m_instance->pingpongBuffer[1].getHeight() != boundSize.y) && boundSize.x > 0.0f && boundSize.y > 0.0f) {
			m_instance->pingpongBuffer[1].resize(boundSize.x, boundSize.y);
		}
		if ((m_instance->outBuffer.getWidth() != boundSize.x || m_instance->outBuffer.getHeight() != boundSize.y) && boundSize.x > 0.0f && boundSize.y > 0.0f) {
			m_instance->outBuffer.resize(boundSize.x, boundSize.y);
		}

		// TODO: Do something about this whole situation above this comment

		Window::setViewport(boundSize.x, boundSize.y);

	}
	void Renderer::end() {
		if (m_instance == nullptr) return;
		
		Times::makeProfile("Renderer Flush");

		glEnable(GL_DEPTH_TEST);
		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);
		glFrontFace(GL_CCW);

		m_instance->GeometryPass();

		glDisable(GL_DEPTH_TEST);

		m_instance->LightingPass();

		m_instance->PostProcessPass();
		
		// Reset Viewport size
		Window::setViewport(m_instance->resetSize.x, m_instance->resetSize.y);		
	}
	void Renderer::submitLight(Entity e) {
		if (!m_instance || (m_instance->lightCount >= maxLightCount) || !e.HasComponent<LightComponent>()) return;

		// Get the Light's information
		auto& light					= e.GetComponent<LightComponent>();
		auto& transform				= e.GetComponent<TransformComponent>();

		// Create a new GPULight
		GPULight gpuLight = {};
		
		gpuLight.position			= vec4(vec3(m_instance->view * vec4(transform.position, 1.0f)), 0.0f);
		gpuLight.direction			= vec4(glm::normalize(mat3(m_instance->view) * glm::normalize(transform.orientation * vec3(0.0f, 0.0f, -1.0f))), 0.0f);
		gpuLight.color				= vec4(light.color, 0.0f);

		gpuLight.halfAngle			= light.halfAngle;
		gpuLight.range				= light.range;
		gpuLight.intensity			= light.intensity;

		gpuLight.type				= static_cast<u32>(light.type);
		gpuLight.enabled			= static_cast<u32>(light.enabled ? 1U : 0U);

		// Push the new GPULight into the lights array
		m_instance->lights[m_instance->lightCount++] = gpuLight;
	}
	void Renderer::submitModel(Entity e, bool selected) {
		if (!m_instance || !e.HasComponent<ModelComponent>()) return;

		// Get the Model's information
		auto& model					= e.GetComponent<ModelComponent>();
		auto& transform				= e.GetComponent<TransformComponent>();

		Ref<Model> modelRef = AssetManager::getModel(model.handle);
		if (!modelRef) return;
		
		// Create a new DrawCmd
		DrawCmd cmd = {};

		cmd.id = (u32)e;
		cmd.model = modelRef;
		cmd.transform = transform;
		cmd.selected = selected;

		// Push the new GPULight into the lights array
		m_instance->drawCommands.push_back(cmd);
	}

	FrameBuffer* Renderer::getFrameBuffer() {
		if (!m_instance) return nullptr;
		return &(m_instance->gBuffer);
	}

} // mk