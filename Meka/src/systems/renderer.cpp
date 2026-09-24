#include <systems/renderer.hpp>
#include <systems/window.hpp>
#include <systems/input.hpp>
#include <systems/times.hpp>

#include <graphics/state.hpp>

#include <graphics/shader.hpp>
#include <graphics/texture.hpp>
#include <utils.hpp>

#include <glad/glad.h>

// TODO: Add a decal thingy for particles and 3D in-game UI.

#pragma region SHADERS

static const char* LineShader = R"(
#type vertex
layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inColor;

layout (location = 0) out vec3 outColor;

uniform mat4 V;
uniform mat4 P;

void main() {
	gl_Position	= P * V * vec4(inPosition, 1.0);
    outColor = inColor;
}



#type fragment
layout (location = 0) in vec3 inColor;
layout (location = 0) out vec4 fragCol;
layout (location = 1) out vec4 brightCol;

void main() {
	fragCol	= vec4(inColor, 1.0);
})";


static const char* BloomShader = R"(
#type vertex
layout (location = 0) in vec2 inPosition;

void main() {
	gl_Position	= vec4(inPosition, 0.0, 1.0);
}



#type fragment
layout (location = 0) out vec4 fragCol;

uniform sampler2D Image;
uniform bool Horizontal;
uniform vec2 Size;

float weight[5] = float[] ( 0.2270276, 0.1945946, 0.1216216, 0.054054, 0.016216 );

void main() {
	
	vec2 UV = gl_FragCoord.xy / Size;
	vec2 texOffset = 1.0 / textureSize( Image, 0 );
	vec3 outCol	= texture( Image, UV ).rgb * weight[0];

	if( Horizontal ) {
		for(int i = 1 ; i < 5; i++) {
			outCol += texture( Image, UV - vec2(texOffset.x * i, 0.0 )).rgb * weight[i];
			outCol += texture( Image, UV + vec2(texOffset.x * i, 0.0 )).rgb * weight[i];
		}
	} else {
		for(int i = 1 ; i < 5; i++) {
			outCol += texture( Image, UV - vec2(0.0, texOffset.y * i )).rgb * weight[i];
			outCol += texture( Image, UV + vec2(0.0, texOffset.y * i )).rgb * weight[i];
		}
	}

	fragCol	= vec4(outCol, 1.0);
})";


static const char* PostProcessShader = R"(
#type vertex
layout (location = 0) in vec2 inPosition;

void main() {
	gl_Position	= vec4(inPosition, 0.0, 1.0);
}



#type fragment
layout (location = 0) out vec4 fragCol;

uniform sampler2D HDR;
uniform sampler2D Bloom;
uniform float Exposure;
uniform float Gamma;
uniform vec2 Size;

void main() {

	vec2 UV = gl_FragCoord.xy / Size;

	vec3 outCol = vec3(0.0);
	vec3 hdrColor = texture(HDR, UV).rgb;
	vec3 bloomColor = texture(Bloom, UV).rgb;

	outCol = hdrColor + bloomColor;
	outCol = vec3(1.0) - exp( -outCol * Exposure );
	outCol = pow(outCol, vec3(1.0 / Gamma));
	
	fragCol	= vec4(outCol, 1.0);

})";


static const char* DirectLightShaderSource = R"(
#type vertex
layout (location = 0) in vec2 inPosition;

void main() {
	gl_Position	= vec4(inPosition, 0.0, 1.0);
}



#type fragment
layout (location = 0) out vec4 fragCol;
layout (location = 1) out vec4 brightCol;

#define ATTENUATION_SMOOTHNESS	0.75
#define MAX_LIGHT_CNT			1024
#define DIRECT_LIGHT			0
#define POINT_LIGHT				1
#define SPOT_LIGHT				2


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

uniform uint LightCount;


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

	for ( uint i = 0; i < LightCount; i++) {
		if ( lights[i].enabled == 0 ) continue;

		LightingResult result;
		result.diffuse = vec3(0.0);
		result.specular = vec3(0.0);
			
		switch ( lights[i].type ) {
			case DIRECT_LIGHT	: result = doDirectLighting( lights[i], V, P, N, specularPower ); break;
			case POINT_LIGHT	: result = doPointLighting( lights[i], V, P, N, specularPower ); break;
			case SPOT_LIGHT		: result = doSpotLighting( lights[i], V, P, N, specularPower ); break;
			default: break;
		};

		lighting.diffuse += result.diffuse;
		lighting.specular += result.specular;
	}
	
	diffuse *= vec4( lighting.diffuse, 1.0 );
	specular *= vec4( lighting.specular, 1.0 );
	
	// ==================== OUTPUT TO TEXTURES ===================
	fragCol	= vec4(( lightAccum + diffuse + specular ).rgb, 1.0);
	brightCol = ( dot(fragCol.rgb, vec3(0.2126, 0.7152, 0.0722) ) > 1.0) ? vec4(fragCol.rgb, 1.0) : vec4(0.0, 0.0, 0.0, 1.0);
})";


static const char* LightVolumeShaderSource = R"(
#type vertex
layout (location = 0) in vec3 inPosition;

uniform mat4 V;
uniform mat4 P;
uniform mat4 M;

void main() {
	gl_Position = P * V * M * vec4(inPosition, 1.0);
}



#type fragment
layout (location = 0) out vec4 fragCol;
layout (location = 1) out vec4 brightCol;

#define ATTENUATION_SMOOTHNESS	0.75
#define MAX_LIGHT_CNT			1024
#define DIRECT_LIGHT			0
#define POINT_LIGHT				1
#define SPOT_LIGHT				2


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
	float specularPower = min(max(0.0, pow(2.0, specular.a * 10.5)), 256.0);	// unpack specularPower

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
	fragCol	= vec4(( diffuse + specular ).rgb, 1.0);
	brightCol = ( dot(fragCol.rgb, vec3(0.2126, 0.7152, 0.0722) ) > 1.0) ? vec4(fragCol.rgb, 1.0) : vec4(0.0, 0.0, 0.0, 1.0);
})";


#pragma endregion SHADERS

namespace mk {

	// Define constants
	constexpr u32 SEGMENTS			= 16u;
	constexpr u32 RINGS				= 8u;
	constexpr f32 PI				= 3.1415927f;

	constexpr i32 BloomDownscale	= 2;

	// Initialize the global renderer instance.
	Renderer* Renderer::m_instance = nullptr;

	void Renderer::Init() {
		if (m_instance == nullptr) {
			m_instance = new Renderer();

			// Load Shaders
			m_instance->modelShader			= AssetManager::makeShader("Engine/ModelShader", { readF("Project/shaders/G.mksa") });

			m_instance->lineShader			= AssetManager::makeShader("Engine/LineShader",			{ LineShader });
			m_instance->bloomShader			= AssetManager::makeShader("Engine/BloomShader",		{ BloomShader });
			m_instance->postProcessShader	= AssetManager::makeShader("Engine/PostProcessShader",	{ PostProcessShader });
			m_instance->directLightShader	= AssetManager::makeShader("Engine/DirectLightShader",	{ DirectLightShaderSource });
			m_instance->lightVolumeShader	= AssetManager::makeShader("Engine/LightVolumeShader",	{ LightVolumeShaderSource });

			// Create Fullscreen Quad Mesh
			{
				std::vector<f32> vertices = {
					 1.0f, -1.0f,
					 1.0f,  1.0f,
					-1.0f,  1.0f,
					-1.0f, -1.0f,
				};
				std::vector<u32> indices = {
					0, 1, 2,
					2, 3, 0
				};
				
				m_instance->quadIndexCount = indices.size();

				
				m_instance->quadVAO.bind();

				VertexLayout layout = {};
				layout.attributes = {
					{ 0, AttributeType::FLOAT2, false, 0 }
				};
		
				m_instance->quadVBO.create(vertices.data(), vertices.size() * sizeof(f32));
				m_instance->quadVAO.setVertexBuffer(0, m_instance->quadVBO, layout);
		
				m_instance->quadIBO.create(indices.data(), indices.size() * sizeof(u32));
				m_instance->quadVAO.setIndexBuffer(m_instance->quadIBO);
				
				m_instance->quadVAO.unbind();
			}
			
			// Create Sphere Mesh
			{
				// Init Arrays
				std::vector<f32> vertices;
				std::vector<u32> indices;

				// Generate vertices
				for (u32 ring = 0; ring <= RINGS; ++ring) {
					f32 v = static_cast<f32>(ring) / static_cast<f32>(RINGS);
					f32 phi = v * PI;

					for (u32 seg = 0; seg <= SEGMENTS; ++seg) {
						f32 u = static_cast<f32>(seg) / static_cast<f32>(SEGMENTS);
						f32 theta = u * 2.0f * PI;

						// spherical to cartesian coordinates
						f32 x = std::sin(phi) * std::cos(theta);
						f32 y = std::cos(phi);
						f32 z = std::sin(phi) * std::sin(theta);

						vertices.push_back(x);
						vertices.push_back(y);
						vertices.push_back(z);
					}
				}

				// Generate indices
				for (u32 ring = 0; ring <= RINGS; ++ring) {
					for (u32 seg = 0; seg <= SEGMENTS; ++seg) {

						u32 current = ring * (SEGMENTS + 1) + seg;
						u32 next = current + SEGMENTS + 1;

						// triangle 1
						indices.push_back(current);
						indices.push_back(next);
						indices.push_back(current + 1);
						
						// triangle 2
						indices.push_back(current + 1);
						indices.push_back(next);
						indices.push_back(next + 1);
					}
				}

				// NB: Remember that the front faces of the light volumes are facing inside the UV-Sphere, so there's no need to cull the front faces.
				m_instance->sphereIndexCount = indices.size();
				

				m_instance->sphereVAO.bind();
		
				VertexLayout layout = {};
				layout.attributes = {
					{ 0, AttributeType::FLOAT3, false, 0 },
				};
		
				m_instance->sphereVBO.create(vertices.data(), vertices.size() * sizeof(f32));
				m_instance->sphereVAO.setVertexBuffer(0, m_instance->sphereVBO, layout);
		
				m_instance->sphereIBO.create(indices.data(), indices.size() * sizeof(u32));
				m_instance->sphereVAO.setIndexBuffer(m_instance->sphereIBO);
				
				m_instance->sphereVAO.unbind();
			}
			
			// Create LineBatch Buffer
			{
				m_instance->linesVAO.bind();

				VertexLayout layout = {};
				layout.attributes = {
					{ 0, AttributeType::FLOAT3, false, offsetof(LineVertex, pos) },
					{ 1, AttributeType::FLOAT3, false, offsetof(LineVertex, col) }
				};
		
				m_instance->linesVBO.create(nullptr, MAX_LINE_VERTEX_COUNT * sizeof(LineVertex), BufferUsage::DYNAMIC);
				m_instance->linesVAO.setVertexBuffer(0, m_instance->linesVBO, layout);
				
				m_instance->linesVAO.unbind();
			}

			// Initialize the Light Storage Buffer Object and Allocate space for the maximum number of lights in GPU memory
			m_instance->lightSBO.create(maxLightCount * sizeof(GPULight), BufferUsage::DYNAMIC);

			// Configure framebuffers
			{
				FrameBufferCreateConfig fbcc0 = {};
				fbcc0.depthTexture = true;
				fbcc0.depthAttachment = TextureFormat::D24S8;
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
				fbcc3.depthAttachment = TextureFormat::D24S8;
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
	

	void Renderer::GeometryPass() {

		ProfileScope("Geometry Pass");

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
		shader->SetMat4("P", data.proj);
		shader->SetMat4("V", data.view);
		
		// Process draw commands
		while (!deferredCmdQueue.empty()) {

			// Pop draw command
			DrawCmd& drawCmd = deferredCmdQueue.back();
			deferredCmdQueue.pop_back();

			// Discard incomplete geometry
			if (drawCmd.mesh->indices.size() < 3) continue;
			
			// Set the Entity ID and Selected Uniforms
			shader->SetUInt("u_entityID", drawCmd.id);
			shader->SetBool("u_selected", false);

			// Set the Model Matrix Uniform
			mat4 transform = glm::translate(mat4(1.0f), drawCmd.transform.position) * glm::toMat4(drawCmd.transform.orientation) * glm::scale(mat4(1.0f), drawCmd.transform.scale);
			shader->SetMat4("M", transform);

			// Set the Material Uniform
			Ref<Material> material = AssetManager::getMaterial(drawCmd.mesh->material);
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
			drawCmd.mesh->vao.bind();
			glDrawElements(GL_TRIANGLES, static_cast<u32>(drawCmd.mesh->indices.size()), GL_UNSIGNED_INT, (const void*)0);
			drawCmd.mesh->vao.unbind();
		}
		
		// Unbind the Geometry Buffer
		unbindFrameBuffer();

	}
	void Renderer::LightingPass() {

		ProfileScope("Lighting Pass");

		ivec2 Size = data.maxBound - data.minBound;
		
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
			shader->SetFloat("Near", data.near);
			shader->SetFloat("Far", data.far);
			shader->SetUInt("LightCount", directLightCount);
			
			shader->SetMat4("InvP", glm::inverse(data.proj));
			shader->SetMat4("InvV", glm::inverse(data.view));
			
			// Bind Samplers
			shader->SetTexture("gLightAccum",	gBuffer.getColorAttachmentID(0),	0);
			shader->SetTexture("gDiffuse",		gBuffer.getColorAttachmentID(1),	1);
			shader->SetTexture("gSpecular",		gBuffer.getColorAttachmentID(2),	2);
			shader->SetTexture("gNormal",		gBuffer.getColorAttachmentID(3),	3);
			shader->SetTexture("gDepth",		gBuffer.getDepthAttachemntID(),		4);
			
			// Bind lightSBO
			lightSBO.bindBase(0);

			// Draw Fullscreen Quad
			quadVAO.bind();
			glDrawElements(GL_TRIANGLES, quadIndexCount, GL_UNSIGNED_INT, (const void*)0);
			quadVAO.unbind();
		}

		// ======== POINT-SPOT LIGHTING PASS ========
		{
			// Get Light Volume Shader then Bind
			Ref<Shader> shader = AssetManager::getShader(lightVolumeShader);
			shader->bind();
			
			// Set Uniforms
			shader->SetVec2("Size", Size.x, Size.y);
			shader->SetFloat("Near", data.near);
			shader->SetFloat("Far", data.far);
			
			shader->SetMat4("P", data.proj);
			shader->SetMat4("V", data.view);
			shader->SetMat4("InvP", glm::inverse(data.proj));
			shader->SetMat4("InvV", glm::inverse(data.view));
			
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
				sphereVAO.bind();
				glDrawElements(GL_TRIANGLES, sphereIndexCount, GL_UNSIGNED_INT, (const void*)0);
				sphereVAO.bind();
			}
		}

		// Rest LightCount
		lightCount = 0;
		directLightCount = 0;
		
		
		// Unbind the Lighting Buffer
		unbindFrameBuffer();
		
		// Reset OpenGL state
		glDepthMask(GL_TRUE);
		glDepthFunc(GL_LESS);
		glCullFace(GL_BACK);
		glDisable(GL_BLEND);
		glDisable(GL_DEPTH_TEST);

	}
	void Renderer::TransparentPass() {

	}
	void Renderer::PostProcessPass() {

		ivec2 Size = data.maxBound - data.minBound;
		ivec2 BloomSize = Size / BloomDownscale;

		if (Input::IsKeyJustPressed(KEY_P)) println("set viewport to [{}, {}]", BloomSize.x, BloomSize.y);

		// ============================== BLOOM ==============================
		{
			
			ProfileScope("Post Process Pass - BLOOM");

			bool firstIteration = true;
			constexpr u32 amount = 4;
			
			Window::setViewport(BloomSize.x, BloomSize.y);
			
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

				// Set Uniforms
				shader->SetBool("Horizontal", true);
				shader->SetVec2("Size", BloomSize.x, BloomSize.y);

				// Bind Sampler (use the Lighting Buffer's bright color texture if this is the first iteration, otherwise use the vertical ping-pong's texture)
				shader->SetTexture("Image", firstIteration ? lBuffer.getColorAttachmentID(1) : pingpongBuffer[0].getColorAttachmentID(0), 0);

				// Draw Fullscreen Quad
				quadVAO.bind();
				glDrawElements(GL_TRIANGLES, quadIndexCount, GL_UNSIGNED_INT, (const void*)0);
				quadVAO.unbind();
				
				// Unbind Ping-Pong Buffer (HORIZONTAL)
				unbindFrameBuffer();



				// Bind Ping-Pong Buffer (VERTICAL)
				bindFrameBuffer(pingpongBuffer[0]);

				// Clear Color Attachments (if this is the first iteration)
				if (firstIteration) {
					glClearColor(0.0, 0.0f, 0.0f, 1.0f);
					glClear(GL_COLOR_BUFFER_BIT);
				}

				// Set Uniforms
				shader->SetBool("Horizontal", false);
				shader->SetVec2("Size", BloomSize.x, BloomSize.y);

				// Bind Sampler (use the horizontal ping-pong's texture)
				shader->SetTexture("Image", pingpongBuffer[1].getColorAttachmentID(0), 0);
				
				// Draw Fullscreen Quad
				quadVAO.bind();
				glDrawElements(GL_TRIANGLES, quadIndexCount, GL_UNSIGNED_INT, (const void*)0);
				quadVAO.unbind();
				
				// Unind Ping-Pong Buffer (VERTICAL)
				unbindFrameBuffer();
				


				// Update The "firstIteration" Flag
				if (firstIteration) firstIteration = false;

			}
			
			Window::setViewport(Size.x, Size.y);

		}
		

		// ============================== FINALIZE ==============================
		{
			ProfileScope("Post Process Pass - OUT");
			
			glEnable(GL_DEPTH_TEST);

			// Bind Output Buffer
			bindFrameBuffer(outBuffer);

			glClearColor(0.0, 0.0f, 0.0f, 1.0f);
			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
			
			// Get Geometry Shader then Bind
			Ref<Shader> shader = AssetManager::getShader(postProcessShader);
			shader->bind();

			// Set Uniforms
			shader->SetFloat("Exposure", data.exposure);
			shader->SetFloat("Gamma", data.gamma);
			shader->SetVec2("Size", Size.x, Size.y);

			// Bind Samplers
			shader->SetTexture("HDR", lBuffer.getColorAttachmentID(0), 0);
			shader->SetTexture("Bloom", pingpongBuffer[1].getColorAttachmentID(0), 1);

			// Draw Fullscreen Quad
			quadVAO.bind();
			glDrawElements(GL_TRIANGLES, quadIndexCount, GL_UNSIGNED_INT, (const void*)0);
			quadVAO.unbind();
				
			// Unbind Output Buffer
			unbindFrameBuffer();

			glDisable(GL_DEPTH_TEST);

		}

	}


	void Renderer::begin(const FrameData& data) {
		if (m_instance == nullptr && !m_instance->active) return;

		// Store FrameData
		m_instance->data				= data;
		m_instance->minBound			= data.minBound;
		m_instance->maxBound			= data.maxBound;
		m_instance->resetSize 			= Window::getViewportSize();

		// Resize FrameBuffers
		ivec2 boundSize = ivec2( data.maxBound.x - data.minBound.x, data.maxBound.y - data.minBound.y );
		ivec2 bloomSize = boundSize / BloomDownscale;

		if (Input::IsKeyJustPressed(KEY_P)) println(" resize to [{}, {}]", bloomSize.x, bloomSize.y);

		m_instance->gBuffer				.tryResize(boundSize.x, boundSize.y);
		m_instance->lBuffer				.tryResize(boundSize.x, boundSize.y);
		m_instance->pingpongBuffer[0]	.tryResize(bloomSize.x, bloomSize.y);
		m_instance->pingpongBuffer[1]	.tryResize(bloomSize.x, bloomSize.y);
		m_instance->outBuffer			.tryResize(boundSize.x, boundSize.y);

		// Set the viewport
		Window::setViewport(boundSize.x, boundSize.y);

		m_instance->active = true;

	}
	void Renderer::end() {
		if (m_instance == nullptr) return;
		
		ProfileScope("Renderer Flush");

		m_instance->GeometryPass();
		m_instance->LightingPass();
		
		// draw lines
		if (m_instance->lineVertexCount >= 2) {
			glEnable(GL_DEPTH_TEST);

			bindFrameBuffer(m_instance->lBuffer);

			Ref<Shader> shader = AssetManager::getShader(m_instance->lineShader);
			shader->bind();
			
			shader->SetMat4("P", m_instance->data.proj);
			shader->SetMat4("V", m_instance->data.view);

			m_instance->linesVAO.bind();
			m_instance->linesVBO.setData(m_instance->lineVerts.data(), m_instance->lineVertexCount * sizeof(LineVertex));
			glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(m_instance->lineVertexCount));
			m_instance->linesVAO.unbind();

			
			unbindFrameBuffer();
			m_instance->lineVertexCount = 0u;
			
			glDisable(GL_DEPTH_TEST);
		}
	
		m_instance->PostProcessPass();
		
		// Reset Viewport size
		Window::setViewport(m_instance->resetSize.x, m_instance->resetSize.y);

		m_instance->active = false;	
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
		
		gpuLight.position			= m_instance->data.view * vec4(transform.position, 1.0f);
		gpuLight.direction			= vec4(glm::normalize(mat3(m_instance->data.view) * glm::normalize(transform.orientation * vec3(0.0f, 0.0f, -1.0f))), 0.0f);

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

		// Create a new `DrawCmd` for every mesh
		for (auto& [name, mesh] : modelRef->getMeshes()) {

			// Get the mesh's material
			Ref<Material> material = AssetManager::getMaterial(mesh.material);

			// Create a new DrawCmd
			DrawCmd cmd = {};
			cmd.id = (u32)e;
			cmd.mesh = &mesh;
			cmd.transform = transform;
			
			// push to the appropriate CmdQueue
			switch (material->pipeline) {
				case Material::Pipeline::DEFERRED:
					m_instance->deferredCmdQueue.push_back(cmd);
					break;

				case Material::Pipeline::FORWARD:
					// m_instance->forwardCmdQueue.push_back(cmd);
					break;

				case Material::Pipeline::CUSTOM:
					// m_instance->customCmdQueue.push_back(cmd);
					break;

				default:
					break;
			}
		}
		
	}

	void Renderer::drawLine(vec3 s, vec3 e, vec3 col) {
		if (!m_instance) return;
		if ((m_instance->lineVertexCount + 2) >= MAX_LINE_VERTEX_COUNT) return;

		// push line vertices
		m_instance->lineVerts[m_instance->lineVertexCount++] = { s, col };
		m_instance->lineVerts[m_instance->lineVertexCount++] = { e, col };
	}

	std::vector<u32> Renderer::getIDs(i32 x, i32 y, i32 w, i32 h) {
		if (!m_instance) return {};

		bindFrameBuffer(m_instance->gBuffer);

		// compute the rect
		i32 X = std::clamp(static_cast<i32>(x - m_instance->minBound.x), 0, m_instance->maxBound.x - m_instance->minBound.x - 1);
		i32 Y = std::clamp(static_cast<i32>(m_instance->maxBound.y - y), 0, m_instance->maxBound.y - m_instance->minBound.y - 1);
		i32 W = w;
		i32 H = h;

		// read pixels from entity ID color attachment
		u32 count = W * H;
		std::vector<u32> pixels(count, 0u);

		glReadBuffer(GL_COLOR_ATTACHMENT4);
		glReadPixels(X, Y, W, H, GL_RED_INTEGER, GL_INT, pixels.data());

		unbindFrameBuffer();

		return pixels;
	}

	FrameBuffer* Renderer::getFrameBuffer() {
		if (!m_instance) return nullptr;
		return &(m_instance->gBuffer);
	}

} // mk