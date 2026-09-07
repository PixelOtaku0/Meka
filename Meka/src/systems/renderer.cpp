#include <systems/renderer.hpp>
#include <systems/window.hpp>
#include <systems/input.hpp>
#include <systems/times.hpp>

#include <graphics/state.hpp>

#include <shader.hpp>
#include <texture.hpp>
#include <utils.hpp>

#include <glad/glad.h>

// TODO: Add a decal thingy for particles and 3D in-game UI.

static const char* LightVolumeShaderSource = R"(
#type vertex

layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inTangent;
layout (location = 2) in vec3 inBitangent;
layout (location = 3) in vec3 inNormal;
layout (location = 4) in vec2 inUV;

uniform mat4 V;
uniform mat4 P;
uniform mat4 M;

void main() {
	gl_Position = P * V * M * vec4(inPosition, 1.0);
}



#type fragment

#define ATTENUATION_SMOOTHNESS	0.75
#define MAX_LIGHT_CNT			1024
#define DIRECT_LIGHT			0
#define POINT_LIGHT				1
#define SPOT_LIGHT				2


layout (location = 0) out vec4 fragCol;
layout (location = 1) out vec4 brightCol;


uniform sampler2D gLightAccum;
uniform sampler2D gDiffuse;
uniform sampler2D gSpecular;
uniform sampler2D gNormal;
uniform sampler2D gDepth;

uniform vec2  Size;
uniform float Near;
uniform float Far;

uniform mat4 InvP;
uniform mat4 InvV;

uniform uint LightIndex;


struct GPULight {
	vec4 positionW;
	vec4 directionW;
	vec4 position;
	vec4 direction;
	vec4 color;
	float halfAngle;
	float range;
	float intensity;
	uint type;
	uint enabled;
};
layout (std430, binding = 0) readonly buffer lightSBO {
	GPULight lights[];
};


struct LightingResult {
	vec3 diffuse;
	vec3 specular;
};

vec3 doDiffuse(GPULight light, vec3 L, vec3 N) {
	float NdotL = max(dot(N, L), 0.0);
	return light.color.rgb * NdotL;
}
vec3 doSpecular(GPULight light, vec3 V, vec3 L, vec3 N, float specularPower) {
	vec3 H = normalize(V + L);
	float NdotH = max(dot(N, H), 0.0);
	return light.color.rgb * pow(NdotH, specularPower);
}
float doAttenuation(GPULight light, float d) {
	return 1.0 - smoothstep(light.range * ATTENUATION_SMOOTHNESS, light.range, d);
}
float doSpotCone(GPULight light, vec3 L) {
	float minCos = cos(radians(light.halfAngle));
	float maxCos = mix(minCos, 1.0, 0.5);
	float cosAng = dot(light.direction.xyz, -L);
	return smoothstep(minCos, maxCos, cosAng);
}

LightingResult doDirectLighting(GPULight light, vec3 V, vec3 P, vec3 N, float specularPower) {
	LightingResult result;

	vec3 L = normalize(-light.direction.xyz);
	result.diffuse = doDiffuse(light, L, N) * light.intensity;
	result.specular = doSpecular(light, V, L, N, specularPower) * light.intensity;

	return result;
}
LightingResult doPointLighting(GPULight light, vec3 V, vec3 P, vec3 N, float specularPower) {
	LightingResult result;

	vec3 L = light.position.xyz - P;
	float distance = length(L);
	L /= distance;

	float attenuation = doAttenuation(light, distance);

	result.diffuse = doDiffuse(light, L, N) * attenuation * light.intensity;
	result.specular = doSpecular(light, V, L, N, specularPower) * attenuation * light.intensity;

	return result;
}
LightingResult doSpotLighting(GPULight light, vec3 V, vec3 P, vec3 N, float specularPower) {
	LightingResult result;

	vec3 L = light.position.xyz - P;
	float distance = length(L);
	L /= distance;

	float attenuation = doAttenuation(light, distance);
	float spotIntensity = doSpotCone(light, L);

	result.diffuse = doDiffuse(light, L, N) * attenuation * light.intensity * spotIntensity;
	result.specular = doSpecular(light, V, L, N, specularPower) * attenuation * light.intensity * spotIntensity;

	return result;
}


void main() {

	// ================ GET THE CURRENT UV COORD =================
	vec2 UV = gl_FragCoord.xy / Size;
	float depth = texture(gDepth, UV).r;
	if (depth >= 1.0) discard;


	// =============== COMPUTE VIEW-SPACE POSITION ===============
	vec4 clipPos = vec4( UV * 2.0 - 1.0, depth * 2.0 - 1.0, 1.0 );
	vec4 viewPos = InvP * clipPos;


	// ================= GET STUFF FROM G-BUFFER ================
	vec4 diffuse = texture(gDiffuse, UV);
	vec4 specular = texture(gSpecular, UV);
	vec4 lightAccum = texture(gLightAccum, UV);
	float specularPower = min(max(pow(2.0, specular.a * 10.5), 0.0), 256.0);	// unpack specularPower


	// ==================== COMPUTE LIGHTING ====================
	vec3 P = viewPos.xyz / viewPos.w;
	vec3 N = texture(gNormal, UV).rgb;
	vec3 V = normalize(-P);

	LightingResult lighting;
	lighting.diffuse = vec3(0.0);
	lighting.specular = vec3(0.0);
		
	if ( lights[LightIndex].enabled != 0 ) {
		
		switch ( lights[LightIndex].type ) {
			case DIRECT_LIGHT	: lighting = doDirectLighting( lights[LightIndex], V, P, N, specularPower ); break;
			case POINT_LIGHT	: lighting = doPointLighting( lights[LightIndex], V, P, N, specularPower ); break;
			case SPOT_LIGHT		: lighting = doSpotLighting( lights[LightIndex], V, P, N, specularPower ); break;
			default: break;
		};
	}
	
	diffuse *= vec4( lighting.diffuse, 1.0 );
	specular *= vec4( lighting.specular, 1.0 );	

	// ==================== OUTPUT TO TEXTURES ===================
	fragCol	= vec4(( lightAccum + diffuse + specular ).rgb, 1.0);
	brightCol = ( dot(fragCol.rgb, vec3(0.2126, 0.7152, 0.0722) ) > 1.0) ? vec4(fragCol.rgb, 1.0) : vec4(0.0, 0.0, 0.0, 1.0);

}
)";

namespace mk {

	// Define constants
	constexpr f32 PI				= 3.1415927f;
	constexpr f32 TWO_PI			= 6.2831855f;

	constexpr u32 SEGMENTS			= 16u;
	constexpr u32 RINGS				= 8u;
	constexpr f32 DPHI      		= PI / RINGS;
	constexpr f32 DTHETA    		= TWO_PI / SEGMENTS;
	constexpr u32 SPHERE_FLOAT_CNT	= SEGMENTS * RINGS * 4 * 3;
	constexpr u32 SPHERE_INDEX_CNT	= SEGMENTS * RINGS * 6;

	// DrawCmd
	DrawCmd::DrawCmd(u32 id, Ref<Model> model, const TransformComponent& transform, bool selected) : id(id), selected(selected), model(model), transform(transform) {}

	// Initialize the global renderer instance.
	Renderer* Renderer::m_instance = nullptr;

	void Renderer::Init() {
		if (m_instance == nullptr) {
			m_instance = new Renderer();

			// Load Shaders
			m_instance->modelShader = AssetManager::makeShader("Engine/ModelShader", { readF("Project/shaders/G.mksa") });
			m_instance->bloomShader = AssetManager::makeShader("Engine/ModelShader", { readF("Project/shaders/PP.mksa") });
			m_instance->finalizeShader = AssetManager::makeShader("Engine/ModelShader", { readF("Project/shaders/F.mksa") });
			
			m_instance->directLightShader = AssetManager::makeShader("Engine/DirectLightShader", { readF("Project/shaders/LC.mksa") });
			m_instance->lightVolumeShader = AssetManager::makeShader("Engine/LightVolumeShader", { LightVolumeShaderSource });

			m_instance->sphereModel = AssetManager::loadModel("Project/models/sphere.glb", {});

			// Create Fullscreen Quad Mesh
			{
				f32 vertices[16] {
					 1.0f, -1.0f,		1.0f, 0.0f,
					 1.0f,  1.0f,		1.0f, 1.0f,
					-1.0f,  1.0f,		0.0f, 1.0f,
					-1.0f, -1.0f,		0.0f, 0.0f,
				};
				u32 indices[6] = {
					0, 1, 2,
					2, 3, 0
				};
				
				m_instance->QuadVAO.bind();
		
				VertexLayout layout = {};
				layout.attributes = {
					{ 0, AttributeType::FLOAT2, false, 0 },
					{ 1, AttributeType::FLOAT2, false, 8 }
				};
		
				m_instance->QuadVBO.create(vertices, 16 * sizeof(f32));
				m_instance->QuadVAO.setVertexBuffer(0, m_instance->QuadVBO, layout);
		
				m_instance->QuadIBO.create(indices, 6 * sizeof(u32));
				m_instance->QuadVAO.setIndexBuffer(m_instance->QuadIBO);
			}
			
			// Create Sphere Mesh
			/*
			{
				// Init Arrays
				f32 vertices[ SPHERE_FLOAT_CNT ];
				u32 indices[ SPHERE_INDEX_CNT ];

				// Generate vertices

				u64 q = 0;	// Current quad

				for (u64 i = 0; i < SEGMENTS; i++) {

					f32 phi0 = (i + 0) * DPHI;	// Current phi value
					f32 phi1 = (i + 1) * DPHI;	// Next phi value

					for (u64 j = 0; j < RINGS; j++) {

						f32 theta0 = (i + 0) * DTHETA;				// Current theta value
						f32 theta1 = ((i + 1) % SEGMENTS) * DTHETA;	// Next theta value

						// Generate Vertices
						
						// Top-Left
						vertices[ q*12 + 0*3 + 0] = sin(phi0) * cos(theta0);
						vertices[ q*12 + 0*3 + 1] = cos(phi0);
						vertices[ q*12 + 0*3 + 2] = sin(phi0) * sin(theta0);
						
						// Top-Right
						vertices[ q*12 + 1*3 + 0] = sin(phi0) * cos(theta1);
						vertices[ q*12 + 1*3 + 1] = cos(phi0);
						vertices[ q*12 + 1*3 + 2] = sin(phi0) * sin(theta1);

						// Bottom-Left
						vertices[ q*12 + 2*3 + 0] = sin(phi1) * cos(theta0);
						vertices[ q*12 + 2*3 + 1] = cos(phi1);
						vertices[ q*12 + 2*3 + 2] = sin(phi1) * sin(theta0);
						
						// Bottom-Right
						vertices[ q*12 + 3*3 + 0] = sin(phi1) * cos(theta1);
						vertices[ q*12 + 3*3 + 1] = cos(phi1);
						vertices[ q*12 + 3*3 + 2] = sin(phi1) * sin(theta1);


						// Generate Indices

						// Triangle 1
						indices[ q*6 + 0 ] = ( q*4 + 2 );
						indices[ q*6 + 1 ] = ( q*4 + 3 );
						indices[ q*6 + 2 ] = ( q*4 + 1 );

						// Triangle 2
						indices[ q*6 + 3 ] = ( q*4 + 1 );
						indices[ q*6 + 4 ] = ( q*4 + 0 );
						indices[ q*6 + 5 ] = ( q*4 + 2 );


						// Increment q
						q += 1;
					}
				}

				// Setup VAO, VBO, and IBO
				m_instance->sphereVAO.bind();
		
				VertexLayout layout = {};
				layout.attributes = {
					{ 0, AttributeType::FLOAT3, false, 0 },
				};
		
				m_instance->sphereVBO.create(vertices, SPHERE_FLOAT_CNT * sizeof(f32));
				m_instance->sphereVAO.setVertexBuffer(0, m_instance->sphereVBO, layout);
		
				m_instance->sphereIBO.create(indices, SPHERE_INDEX_CNT * sizeof(u32));
				m_instance->sphereVAO.setIndexBuffer(m_instance->sphereIBO);
				
				m_instance->sphereVAO.unbind();
			}
			
			*/
			// Initialize the Light Storage Buffer Object and Allocate space for the maximum number of lights in GPU memory
			m_instance->lightSBO.create(maxLightCount * sizeof(GPULight), BufferUsage::DYNAMIC);

			// Configure framebuffers
			{
				FrameBufferCreateConfig fbcc0 = {};
				fbcc0.depthTexture = true;
				fbcc0.depthAttachment = TextureFormat::D32;
				fbcc0.colorAttachments = {
					TextureFormat::RGBA16F,		// 0 - Light Accumulation
					TextureFormat::RGBA,		// 1 - Diffuse
					TextureFormat::RGBA,		// 2 - Specular
					TextureFormat::RGBA16F,		// 3 - Normal
					TextureFormat::R32UI		// 4 - Entity ID	TODO: remove this from here, this should go into the final buffer
				};
				m_instance->gBuffer.setData(fbcc0);
				
				FrameBufferCreateConfig fbcc1 = {};
				fbcc1.colorAttachments = {
					TextureFormat::RGBA16F,		// 5 - Lighting
					TextureFormat::RGBA16F,		// 6 - Bright Light
				};
				m_instance->lBuffer.setData(fbcc1);
				
				FrameBufferCreateConfig fbcc2 = {};
				fbcc2.colorAttachments = {
					TextureFormat::RGBA16F,		// 7,8 - Color
				};
				m_instance->pingpongBuffer[0].setData(fbcc2);
				m_instance->pingpongBuffer[1].setData(fbcc2);
				
				FrameBufferCreateConfig fbcc3 = {};
				fbcc3.colorAttachments = {
					TextureFormat::RGBA,		// 9 - Color
				};
				m_instance->outBuffer.setData(fbcc3);
			}
		}
	}

	void Renderer::Shutdown() {
		if (m_instance != nullptr) {
			delete m_instance;
			m_instance = nullptr;
		}
	}

	Renderer::Renderer() {
		
	}
	

	void Renderer::GeometryPass() {

		Times::makeProfile("Geometry Pass");

		// Configure OpenGL state
		glEnable(GL_DEPTH_TEST);
		glEnable(GL_CULL_FACE);
		glFrontFace(GL_CCW);
		glCullFace(GL_BACK);
		
		// Bind Geometry Buffer
		bindFrameBuffer(gBuffer);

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
		unbindFrameBuffer();

	}
	void Renderer::LightingPass() {

		Times::makeProfile("Lighting Pass");

		ivec2 Size = maxBound - minBound;
		Ref<Model> sphereRef = AssetManager::getModel(sphereModel);
		Mesh& mesh = sphereRef->getMeshes().at("Sphere");					// TODO: Check for errors here. In fact, generate this mesh procedurally
		
		glEnable(GL_DEPTH_TEST);
		
		// Bind Lighting Buffer
		bindFrameBuffer(lBuffer);

		// Clear Color and Depth Attachments
		glClearColor(0.0, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Copy depth buffer contents
		bindFrameBuffer(gBuffer, FrameBufferUsage::READ);
		bindFrameBuffer(lBuffer, FrameBufferUsage::DRAW);
		glBlitFramebuffer(0, 0, Size.x, Size.y, 0, 0, Size.x, Size.y, GL_DEPTH_BUFFER_BIT, GL_NEAREST);

		// Rebind Lighting Buffer
		bindFrameBuffer(lBuffer);

		// Sort Lights by type (i.e. DIRECT, SPOT, then SPOT). NB: for lights of the same type, `std::sort` isn't guaranteed to place the lights in their origional order, I don't think that'll be a problem tho
		std::sort(lights.begin(), lights.begin() + lightCount, [](const GPULight& a, const GPULight& b) -> bool { return (a.type < b.type); });
		lightSBO.setData(lights.data(), lightCount * sizeof(GPULight));

		glDepthMask(GL_FALSE);
		glDepthFunc(GL_GEQUAL);

		glEnable(GL_BLEND);
		glBlendFunc(GL_ONE, GL_ONE);

		glEnable(GL_CULL_FACE);
		glFrontFace(GL_CCW);
		glCullFace(GL_BACK);

		// ========== DIRECT LIGHTING PASS ==========
		{
			// Get Direct Light Shader then Bind
			Ref<Shader> shader = AssetManager::getShader(directLightShader);
			shader->bind();
			
			// Set Uniforms
			shader->SetVec2("Size", Size.x, Size.y);
			shader->SetFloat("Near", near);
			shader->SetFloat("Far", far);
			shader->SetUInt("LightCount", directLightCount);
			
			shader->SetMat4("InvP", glm::inverse(proj));
			shader->SetMat4("InvV", glm::inverse(view));
			
			// Bind Samplers
			shader->SetTexture("gLightAccum",	gBuffer.getColorAttachmentID(0),	0);
			shader->SetTexture("gDiffuse",		gBuffer.getColorAttachmentID(1),	1);
			shader->SetTexture("gSpecular",		gBuffer.getColorAttachmentID(2),	2);
			shader->SetTexture("gNormal",		gBuffer.getColorAttachmentID(3),	3);
			shader->SetTexture("gDepth",		gBuffer.getDepthAttachemntID(),		4);
			
			// Bind lightSBO
			lightSBO.bindBase(0);

			// Draw Fullscreen Quad
			QuadVAO.bind();
			glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (const void*)0);
			QuadVAO.unbind();
		}

		glCullFace(GL_FRONT);

		// ======== POINT-SPOT LIGHTING PASS ========
		{
			// Get Light Volume Shader then Bind
			Ref<Shader> shader = AssetManager::getShader(lightVolumeShader);
			shader->bind();
			
			// Set Uniforms
			shader->SetVec2("Size", Size.x, Size.y);
			shader->SetFloat("Near", near);
			shader->SetFloat("Far", far);
			
			shader->SetMat4("P", proj);
			shader->SetMat4("V", view);
			shader->SetMat4("InvP", glm::inverse(proj));
			shader->SetMat4("InvV", glm::inverse(view));
			
			// Bind Samplers
			shader->SetTexture("gLightAccum",	gBuffer.getColorAttachmentID(0),	0);
			shader->SetTexture("gDiffuse",		gBuffer.getColorAttachmentID(1),	1);
			shader->SetTexture("gSpecular",		gBuffer.getColorAttachmentID(2),	2);
			shader->SetTexture("gNormal",		gBuffer.getColorAttachmentID(3),	3);
			shader->SetTexture("gDepth",		gBuffer.getDepthAttachemntID(),		4);
			
			// Bind lightSBO
			lightSBO.bindBase(0);

			// Draw Light Volume Spheres for `Point Lights` and `Spot Lights`
			for (u32 i = directLightCount; i < lightCount; i++) {
				
				// Set Uniforms
				shader->SetMat4("M", glm::translate(mat4(1.0f), vec3(lights[i].positionW)) * glm::scale(mat4(1.0f), vec3(lights[i].range)));
				shader->SetUInt("LightIndex", i);

				// Draw Sphere Volume Mesh
				mesh.vao.bind();
				glDrawElements(GL_TRIANGLES, mesh.indices.size(), GL_UNSIGNED_INT, (const void*)0);
				mesh.vao.unbind();

			}
		}

		// Rest LightCount
		lightCount = 0;
		directLightCount = 0;
		
		glDepthMask(GL_TRUE);
		glDepthFunc(GL_LESS);
		glCullFace(GL_BACK);
		glDisable(GL_BLEND);
		
		// Unbind the Lighting Buffer
		unbindFrameBuffer();

	}
	void Renderer::TransparentPass() {

	}
	void Renderer::PostProcessPass() {


		// ============================== BLOOM ==============================
		{
			
			Times::makeProfile("Post Process Pass - BLOOM");

			bool firstIteration = true;
			constexpr u32 amount = 0;
			
			// Get Geometry Shader then Bind
			Ref<Shader> shader = AssetManager::getShader(bloomShader);
			shader->bind();
			
			for (u32 i = 0; i < amount; i++) {
			
				// Bind Ping-Pong Buffer (HORIZONTAL)
				bindFrameBuffer(pingpongBuffer[1]);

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
				unbindFrameBuffer();



				// Bind Ping-Pong Buffer (VERTICAL)
				bindFrameBuffer(pingpongBuffer[0]);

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
				unbindFrameBuffer();
				


				// Update The "firstIteration" Flag
				if (firstIteration) firstIteration = false;

			}

		}
		

		// ============================== FINALIZE ==============================
		{
			Times::makeProfile("Post Process Pass - OUT");

			// Bind Output Buffer
			bindFrameBuffer(outBuffer);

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
			unbindFrameBuffer();

		}

	}


	void Renderer::begin(const FrameData& data) {
		if (m_instance == nullptr) return;

		// Store FrameData
		m_instance->near				= data.near;
		m_instance->far					= data.far;
		m_instance->eye					= data.eye;
		m_instance->proj				= data.proj;
		m_instance->view				= data.view;
		m_instance->minBound			= data.minBound;
		m_instance->maxBound			= data.maxBound;
		m_instance->resetSize 			= Window::getViewportSize();

		// Resize FrameBuffers
		ivec2 boundSize = ivec2( data.maxBound.x - data.minBound.x, data.maxBound.y - data.minBound.y );

		m_instance->gBuffer				.tryResize(boundSize.x, boundSize.y);
		m_instance->lBuffer				.tryResize(boundSize.x, boundSize.y);
		m_instance->pingpongBuffer[0]	.tryResize(boundSize.x, boundSize.y);
		m_instance->pingpongBuffer[1]	.tryResize(boundSize.x, boundSize.y);
		m_instance->outBuffer			.tryResize(boundSize.x, boundSize.y);

		// Set the viewport
		Window::setViewport(boundSize.x, boundSize.y);

	}
	void Renderer::end() {
		if (m_instance == nullptr) return;
		
		Times::makeProfile("Renderer Flush");

		m_instance->GeometryPass();
		m_instance->LightingPass();
		// m_instance->PostProcessPass();
		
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
		
		gpuLight.positionW			= vec4(transform.position, 1.0f);
		gpuLight.directionW			= vec4(glm::normalize(glm::normalize(transform.orientation * vec3(0.0f, 0.0f, -1.0f))), 0.0f);
		
		gpuLight.position			= m_instance->view * vec4(transform.position, 1.0f);
		gpuLight.direction			= vec4(glm::normalize(mat3(m_instance->view) * glm::normalize(transform.orientation * vec3(0.0f, 0.0f, -1.0f))), 0.0f);

		gpuLight.color				= vec4(light.color, 0.0f);

		gpuLight.halfAngle			= light.halfAngle;
		gpuLight.range				= light.range;
		gpuLight.intensity			= light.intensity;

		gpuLight.type				= static_cast<u32>(light.type);
		gpuLight.enabled			= static_cast<u32>(light.enabled ? 1U : 0U);

		// Push the new GPULight into the lights array
		if (gpuLight.type == 0) m_instance->directLightCount++;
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