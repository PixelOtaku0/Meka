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
// TODO: Add shadow mapping

#pragma region SHADERS

// The shader to be used to write the object's material and other properties to the to the `Geometry Buffer`
static const char* GeometryShader = R"(
#type vertex
layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inTangent;
layout (location = 2) in vec3 inBitangent;
layout (location = 3) in vec3 inNormal;
layout (location = 4) in vec2 inUV;
layout (location = 0) out vec3 outPosition;
layout (location = 1) out vec3 outTangent;
layout (location = 2) out vec3 outBitangent;
layout (location = 3) out vec3 outNormal;
layout (location = 4) out vec2 outUV;

uniform mat4 V;
uniform mat4 P;
uniform mat4 M;

void main() {
	mat4 MV			= V * M;
	gl_Position		= P * MV * vec4(inPosition, 1.0);
	outPosition		= vec3(MV * vec4(inPosition, 1.0));

	mat3 nM			= inverse(transpose(mat3(V * M)));
	outTangent		= nM * inTangent;
	outBitangent	= nM * inBitangent;
	outNormal		= nM * inNormal;

	outUV			= inUV;
}


#type fragment
layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inTangent;
layout (location = 2) in vec3 inBitangent;
layout (location = 3) in vec3 inNormal;
layout (location = 4) in vec2 inUV;
layout (location = 0) out vec4 gEmissive;
layout (location = 1) out vec4 gAlbedo;
layout (location = 2) out vec4 gMaterial;
layout (location = 3) out vec4 gNormal;
layout (location = 4) out uint gEntityID;

struct Material {
	float metallic;
	float roughness;
	float opacity;
	float alphaThreshold;
	bool hasAlbedoTexture;
	bool hasOpacityTexture;
	bool hasEmissiveTexture;
	bool hasNormalTexture;
	bool hasMetallicTexture;
	bool hasRoughnessTexture;
	bool hasAmbientOcclusionTexture;
	sampler2D albedoTexture;
	sampler2D opacityTexture;
	sampler2D emissiveTexture;
	sampler2D normalTexture;
	sampler2D metallicTexture;
	sampler2D roughnessTexture;
	sampler2D ambientOcclusionTexture;
	vec4 albedoColor;
	vec4 emissiveColor;
};
uniform Material mat;

uniform uint EntityID;

vec2 encode(vec3 n) {
	n.xy /= (abs(n.x) + abs(n.y) + abs(n.z));
	if (n.z < 0.0) {
        vec2 old_n = n.xy;
        n.xy = (1.0 - abs(old_n.yx)) * vec2(old_n.x >= 0.0 ? 1.0 : -1.0, old_n.y >= 0.0 ? 1.0 : -1.0);
    }
	return n.xy;
}

void main() {
	vec4 albedo = mat.albedoColor;
	if (mat.hasAlbedoTexture) albedo *= texture(mat.albedoTexture, inUV);

	float opacity = mat.opacity;
	if (mat.hasOpacityTexture) opacity *= texture(mat.opacityTexture, inUV).r;
	if (opacity < mat.alphaThreshold) discard;

	vec4 emissive = mat.emissiveColor;
	if (mat.hasEmissiveTexture) emissive *= texture(mat.emissiveTexture, inUV);

	vec2 normal = encode(normalize(inNormal));
	if (mat.hasNormalTexture) {
		mat3 TBN = mat3(normalize(inTangent), normalize(inBitangent), normalize(inNormal));
		vec3 n = texture(mat.normalTexture, inUV).xyz;
		n = n * 2.0 - 1.0;
		n = normalize(TBN * n);
		normal = encode(n);
	}

	float metallic = mat.metallic;
	if (mat.hasMetallicTexture) metallic *= texture(mat.metallicTexture, inUV).r;

	float roughness = mat.roughness;
	if (mat.hasRoughnessTexture) roughness *= texture(mat.roughnessTexture, inUV).r;

	float ao = 1.0;
	if (mat.hasAmbientOcclusionTexture) ao = texture(mat.ambientOcclusionTexture, inUV).r;

	gEmissive	= vec4(emissive.rgb, 1.0);
	gAlbedo		= vec4(albedo.rgb, 1.0);
	gMaterial	= vec4(metallic, roughness, ao, 1.0);
	gNormal		= vec4(normal.xy, 0.0, 1.0);
	gEntityID	= EntityID;
})";


// A flat color shader to be used to draw debug lines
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


// The shader to be used to blur the `Bright Light Buffer` (for bloom)
static const char* GausianBurShader = R"(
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
	vec2 texSize = textureSize(Image, 0);
	vec2 texOffset = 1.0 / texSize;

	vec2 halfTexel = 0.5 / texSize;
	vec2 minUV = halfTexel;
	vec2 maxUV = 1.0 - halfTexel;

	vec3 outCol	= texture(Image, UV).rgb * weight[0];
	float totalWeight = weight[0];

	for(int i = 1; i < 5; i++) {
		vec2 offset = Horizontal ? vec2(texOffset.x * float(i), 0.0) : vec2(0.0, texOffset.y * float(i));

		vec2 uvMinus = clamp(UV - offset, minUV, maxUV);
		if (uvMinus.x >= 0.0 && uvMinus.y >= 0.0) {
			outCol += texture( Image, uvMinus).rgb * weight[i];
			totalWeight += weight[i];
		}

		vec2 uvPlus = clamp(UV + offset, minUV, maxUV);
		if (uvPlus.x <= 1.0 && uvPlus.y <= 1.0) {
			outCol += texture( Image, uvPlus).rgb * weight[i];
			totalWeight += weight[i];
		}
	}

	fragCol	= vec4((outCol / totalWeight), 1.0);
})";


// The shader to be used to apply some post-processing effects to the final render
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


// The shader to be used to apply lighting from a direct light
static const char* DirectLightShader = R"(
#type vertex
layout (location = 0) in vec2 inPosition;

void main() {
	gl_Position = vec4(inPosition, 0.0, 1.0);
}


#type fragment
layout (location = 0) out vec4 fragCol;
layout (location = 1) out vec4 brightCol;

#define ATTENUATION_SMOOTHNESS 0.75
#define MAX_LIGHT_CNT          1024
#define DIRECT_LIGHT           0
#define POINT_LIGHT            1
#define SPOT_LIGHT             2
#define PI                     3.14159265359
#define EPSILON                0.0001

layout (location = 0) uniform sampler2D gEmissive;
layout (location = 1) uniform sampler2D gAlbedo;
layout (location = 2) uniform sampler2D gMaterial;
layout (location = 3) uniform sampler2D gNormal;
layout (location = 4) uniform sampler2D gDepth;

uniform vec2 Size;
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
};

layout (std430, binding = 0) readonly buffer LightSBO {
	GPULight lights[];
};

vec3 decode(vec2 uv) {
	vec3 n = vec3(uv.x, uv.y, 1.0 - abs(uv.x) - abs(uv.y));
	float t = max(-n.z, 0.0);
	n.x += n.x >= 0.0 ? -t : t;
	n.y += n.y >= 0.0 ? -t : t;
	return normalize(n);
}

float DistributionGGX(vec3 N, vec3 H, float roughness) {
	float a      = roughness * roughness;
	float a2     = a * a;
	float NdotH  = max(dot(N, H), 0.0);
	float NdotH2 = NdotH * NdotH;

	float num   = a2;
	float denom = (NdotH2 * (a2 - 1.0) + 1.0);
	denom       = PI * denom * denom;

	return num / max(denom, EPSILON);
}
float GeometrySchlickGGX(float NdotV, float roughness) {
	float r     = (roughness + 1.0);
	float k     = (r * r) / 8.0;

	float num   = NdotV;
	float denom = NdotV * (1.0 - k) + k;

	return num / max(denom, EPSILON);
}
float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
	float NdotV = max(dot(N, V), 0.0);
	float NdotL = max(dot(N, L), 0.0);

	float ggx2 = GeometrySchlickGGX(NdotV, roughness);
	float ggx1 = GeometrySchlickGGX(NdotL, roughness);

	return ggx1 * ggx2;
}
vec3 FresnelSchlick(float cosTheta, vec3 F0) {
	return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}
vec3 CookTorranceBRDF(vec3 N, vec3 V, vec3 L, vec3 F0, float metallic, float roughness, vec3 albedo) {
	float NdotV = max(dot(N, V), 0.0);
	float NdotL = max(dot(N, L), 0.0);
	if (NdotV <= 0.0 || NdotL <= 0.0) return vec3(0.0);

	vec3 H = normalize(V + L);

	float D = DistributionGGX(N, H, roughness);
	float G = GeometrySmith(N, V, L, roughness);
	vec3  F = FresnelSchlick(max(dot(H, V), 0.0), F0);

	vec3 kS = F;
	vec3 kD = (vec3(1.0) - kS) * (1.0 - metallic);

	vec3 diffuse = kD * (albedo / PI);

	vec3 numerator   = D * G * F;
	float denominator = 4.0 * NdotV * NdotL;
	vec3 specular    = numerator / max(denominator, EPSILON);

	return diffuse + specular;
}

vec3 doDirectLighting(GPULight light, vec3 P, vec3 N, vec3 V, vec3 F0, float metallic, float roughness, vec3 albedo) {
	vec3 L = normalize(-light.direction.xyz);
	float NdotL = max(dot(N, L), 0.0);

	vec3 BRDF = CookTorranceBRDF(N, V, L, F0, metallic, roughness, albedo);
	vec3 radiance = light.color.rgb * light.intensity;

	return BRDF * radiance * NdotL;
}

void main() {

	vec2 UV				= gl_FragCoord.xy / Size;
	float depth			= texture(gDepth, UV).r;
	if (depth >= 1.0) discard;

	vec4 clipPos		= vec4(UV * 2.0 - 1.0, depth * 2.0 - 1.0, 1.0);
	vec4 viewPos		= InvP * clipPos;

	vec4 EmissiveTex	= texture(gEmissive, UV);
	vec4 AlbedoTex		= texture(gAlbedo, UV);
	vec4 MaterialTex	= texture(gMaterial, UV);
	vec4 NormalTex		= texture(gNormal, UV);

	vec3 emissive		= EmissiveTex.rgb;
	vec3 albedo			= AlbedoTex.rgb;
	float metallic		= MaterialTex.x;
	float roughness		= clamp(MaterialTex.y, 0.01, 1.0);
	float ao			= MaterialTex.z;
	vec3 F0				= mix(vec3(0.04), albedo, metallic);

	vec3 P				= viewPos.xyz / viewPos.w;
	vec3 N				= decode(NormalTex.xy);
	vec3 V				= normalize(-P);

	vec3 Lo = vec3(0.0);
	for (uint i = 0; i < LightCount; i++) {
		Lo += doDirectLighting(lights[i], P, N, V, F0, metallic, roughness, albedo);
	}

	vec3 ambient		= vec3(0.03) * albedo * ao;
	vec3 color			= ambient + Lo + emissive;

	fragCol				= vec4(color + 0.2, 1.0);
	brightCol			= (dot(color, vec3(0.2126, 0.7152, 0.0722)) > 1.0) ? vec4(color, 1.0) : vec4(0.0, 0.0, 0.0, 1.0);
}
)";


// The shader to be used to apply lighting from a point/spot light
static const char* LightVolumeShader = R"(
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

#define ATTENUATION_SMOOTHNESS 0.75
#define MAX_LIGHT_CNT          1024
#define DIRECT_LIGHT           0
#define POINT_LIGHT            1
#define SPOT_LIGHT             2
#define PI                     3.14159265359
#define EPSILON                0.0001

layout (location = 0) uniform sampler2D gEmissive;
layout (location = 1) uniform sampler2D gAlbedo;
layout (location = 2) uniform sampler2D gMaterial;
layout (location = 3) uniform sampler2D gNormal;
layout (location = 4) uniform sampler2D gDepth;

uniform vec2 Size;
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
};

layout (std430, binding = 0) readonly buffer LightSBO {
	GPULight lights[];
};

vec3 decode(vec2 uv) {
	vec3 n = vec3(uv.x, uv.y, 1.0 - abs(uv.x) - abs(uv.y));
	float t = max(-n.z, 0.0);
	n.x += n.x >= 0.0 ? -t : t;
	n.y += n.y >= 0.0 ? -t : t;
	return normalize(n);
}

float DistributionGGX(vec3 N, vec3 H, float roughness) {
	float a      = roughness * roughness;
	float a2     = a * a;
	float NdotH  = max(dot(N, H), 0.0);
	float NdotH2 = NdotH * NdotH;

	float num   = a2;
	float denom = (NdotH2 * (a2 - 1.0) + 1.0);
	denom       = PI * denom * denom;

	return num / max(denom, EPSILON);
}
float GeometrySchlickGGX(float NdotV, float roughness) {
	float r     = (roughness + 1.0);
	float k     = (r * r) / 8.0;

	float num   = NdotV;
	float denom = NdotV * (1.0 - k) + k;

	return num / max(denom, EPSILON);
}
float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
	float NdotV = max(dot(N, V), 0.0);
	float NdotL = max(dot(N, L), 0.0);

	float ggx2 = GeometrySchlickGGX(NdotV, roughness);
	float ggx1 = GeometrySchlickGGX(NdotL, roughness);

	return ggx1 * ggx2;
}
vec3 FresnelSchlick(float cosTheta, vec3 F0) {
	return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}
vec3 CookTorranceBRDF(vec3 N, vec3 V, vec3 L, vec3 F0, float metallic, float roughness, vec3 albedo) {
	float NdotV = max(dot(N, V), 0.0);
	float NdotL = max(dot(N, L), 0.0);
	if (NdotV <= 0.0 || NdotL <= 0.0) return vec3(0.0);

	vec3 H = normalize(V + L);

	float D = DistributionGGX(N, H, roughness);
	float G = GeometrySmith(N, V, L, roughness);
	vec3  F = FresnelSchlick(max(dot(H, V), 0.0), F0);

	vec3 kS = F;
	vec3 kD = (vec3(1.0) - kS) * (1.0 - metallic);

	vec3 diffuse = kD * (albedo / PI);

	// Cook-Torrance Specular BRDF formula: (D * G * F) / (4 * NdotV * NdotL)
	vec3 numerator   = D * G * F;
	float denominator = 4.0 * NdotV * NdotL;
	vec3 specular    = numerator / max(denominator, EPSILON);

	return diffuse + specular;
}

float doAttenuation(GPULight light, float d) {
	float attenuation = 1.0 / max(d * d, EPSILON);
	float factor = d / light.range;
	float window = clamp(1.0 - (factor * factor * factor * factor), 0.0, 1.0);

	return attenuation * (window * window);
}
float doSpotCone(GPULight light, vec3 L) {
	float minCos = cos(radians(light.halfAngle));
	float maxCos = mix(minCos, 1.0, 0.5);
	float cosAng = dot(light.direction.xyz, -L);
	return smoothstep(minCos, maxCos, cosAng);
}

vec3 doPointLighting(GPULight light, vec3 P, vec3 N, vec3 V, vec3 F0, float metallic, float roughness, vec3 albedo) {
	vec3 L = light.position.xyz - P;
	float distance = length(L);
	if (distance >= light.range) return vec3(0.0);

	L /= distance;
	float NdotL = max(dot(N, L), 0.0);
	float attenuation = doAttenuation(light, distance);

	vec3 BRDF = CookTorranceBRDF(N, V, L, F0, metallic, roughness, albedo);
	vec3 radiance = light.color.rgb * light.intensity * (1.0 / (4.0 * PI)) * attenuation;

	return BRDF * radiance * NdotL;
}
vec3 doSpotLighting(GPULight light, vec3 P, vec3 N, vec3 V, vec3 F0, float metallic, float roughness, vec3 albedo) {
	vec3 L = light.position.xyz - P;
	float distance = length(L);
	if (distance >= light.range) return vec3(0.0);

	L /= distance;
	float NdotL = max(dot(N, L), 0.0);
	float attenuation = doAttenuation(light, distance);
	float spotIntensity = doSpotCone(light, L);

	vec3 BRDF = CookTorranceBRDF(N, V, L, F0, metallic, roughness, albedo);
	vec3 radiance = light.color.rgb * light.intensity * (1.0 / (2.0 * PI * (1.0 - cos(radians(light.halfAngle))))) * attenuation * spotIntensity;

	return BRDF * radiance * NdotL;
}

void main() {

	vec2 UV				= gl_FragCoord.xy / Size;
	float depth			= texture(gDepth, UV).r;
	if (depth >= 1.0) discard;

	vec4 clipPos		= vec4(UV * 2.0 - 1.0, depth * 2.0 - 1.0, 1.0);
	vec4 viewPos		= InvP * clipPos;

	vec4 EmissiveTex	= texture(gEmissive, UV);
	vec4 AlbedoTex		= texture(gAlbedo, UV);
	vec4 MaterialTex	= texture(gMaterial, UV);
	vec4 NormalTex		= texture(gNormal, UV);

	vec3 emissive		= EmissiveTex.rgb;
	vec3 albedo			= AlbedoTex.rgb;
	float metallic		= MaterialTex.x;
	float roughness		= clamp(MaterialTex.y, 0.1, 1.0);
	float ao			= MaterialTex.z;
	vec3 F0				= mix(vec3(0.04), albedo, metallic);

	vec3 P				= viewPos.xyz / viewPos.w;
	vec3 N				= decode(NormalTex.xy);
	vec3 V				= normalize(-P);

	vec3 Lo = vec3(0.0);
	switch (lights[LightIndex].type) {
		case POINT_LIGHT:  Lo = doPointLighting(lights[LightIndex], P, N, V, F0, metallic, roughness, albedo); break;
		case SPOT_LIGHT:   Lo = doSpotLighting(lights[LightIndex], P, N, V, F0, metallic, roughness, albedo); break;
		default: break;
	}

	fragCol				= vec4(Lo, 1.0);
	brightCol			= (dot(Lo, vec3(0.2126, 0.7152, 0.0722)) > 1.0) ? vec4(Lo, 1.0) : vec4(0.0, 0.0, 0.0, 1.0);
})";


#pragma endregion SHADERS

namespace mk {

	// Define constants
	constexpr u32 SEGMENTS			= 16u;
	constexpr u32 RINGS				= 8u;
	constexpr f32 PI				= 3.1415927f;

	// Initialize the global renderer instance.
	Renderer* Renderer::m_instance = nullptr;

	void Renderer::Init() {
		if (m_instance == nullptr) {

			// instatiate renderer
			m_instance = new Renderer();

			// Load Shaders
			{
				m_instance->geometryShader		= AssetManager::makeShader("Engine/GeometryShader",		{ GeometryShader });
				m_instance->lightVolumeShader	= AssetManager::makeShader("Engine/LightVolumeShader",	{ LightVolumeShader });
				m_instance->directLightShader	= AssetManager::makeShader("Engine/DirectLightShader",	{ DirectLightShader });
				m_instance->lineShader			= AssetManager::makeShader("Engine/LineShader",			{ LineShader });
				m_instance->bloomShader			= AssetManager::makeShader("Engine/BloomShader",		{ GausianBurShader });
				m_instance->postProcessShader	= AssetManager::makeShader("Engine/PostProcessShader",	{ PostProcessShader });
			}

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

				
				// create GPU Buffers
				m_instance->quadVAO = VertexArray::create();
				m_instance->quadVBO = VertexBuffer::create();
				m_instance->quadIBO = IndexBuffer::create();

				bindVertexArray(m_instance->quadVAO);

				VertexLayout layout = {};
				layout.attributes = {
					{ 0, AttributeType::FLOAT2, false, 0 }
				};
		
				m_instance->quadVBO->alloc(vertices.data(), vertices.size() * sizeof(f32));
				m_instance->quadVAO->setVertexBuffer(0, m_instance->quadVBO, layout);
		
				m_instance->quadIBO->alloc(indices.data(), indices.size() * sizeof(u32));
				m_instance->quadVAO->setIndexBuffer(m_instance->quadIBO);
				
				unbindVertexArray();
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
				for (u32 ring = 0; ring < RINGS; ++ring) {
					for (u32 seg = 0; seg < SEGMENTS; ++seg) {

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
				
				// create GPU buffers
				m_instance->sphereVAO = VertexArray::create();
				m_instance->sphereVBO = VertexBuffer::create();
				m_instance->sphereIBO = IndexBuffer::create();

				bindVertexArray(m_instance->sphereVAO);
		
				VertexLayout layout = {};
				layout.attributes = {
					{ 0, AttributeType::FLOAT3, false, 0 },
				};
		
				m_instance->sphereVBO->alloc(vertices.data(), vertices.size() * sizeof(f32));
				m_instance->sphereVAO->setVertexBuffer(0, m_instance->sphereVBO, layout);
		
				m_instance->sphereIBO->alloc(indices.data(), indices.size() * sizeof(u32));
				m_instance->sphereVAO->setIndexBuffer(m_instance->sphereIBO);
				
				unbindVertexArray();
			}
			
			// Create LineBatch Buffer
			{
				
				// create GPU buffers
				m_instance->linesVAO = VertexArray::create();
				m_instance->linesVBO = VertexBuffer::create();

				bindVertexArray(m_instance->linesVAO);

				VertexLayout layout = {};
				layout.attributes = {
					{ 0, AttributeType::FLOAT3, false, offsetof(LineVertex, pos) },
					{ 1, AttributeType::FLOAT3, false, offsetof(LineVertex, col) }
				};
		
				m_instance->linesVBO->alloc(nullptr, MAX_LINE_VERTEX_COUNT * sizeof(LineVertex), BufferUsage::DYNAMIC);
				m_instance->linesVAO->setVertexBuffer(0, m_instance->linesVBO, layout);
				
				unbindVertexArray();
			}

			// Initialize the Light Storage Buffer Object and Allocate space for the maximum number of lights in GPU memory
			m_instance->lightSBO = StorageBuffer::create();
			m_instance->lightSBO->alloc(maxLightCount * sizeof(GPULight), BufferUsage::DYNAMIC);

			// Configure framebuffers
			{
				// create GPU buffers
				m_instance->gBuffer =			FrameBuffer::create();
				m_instance->lBuffer =			FrameBuffer::create();
				m_instance->pingpongBuffer[0] = FrameBuffer::create();
				m_instance->pingpongBuffer[1] = FrameBuffer::create();
				m_instance->outBuffer =			FrameBuffer::create();

				FrameBufferCreateConfig fbcc0 = {};
				fbcc0.depthTexture = true;
				fbcc0.depthAttachment = TextureFormat::D24S8;
				fbcc0.colorAttachments = {
					TextureFormat::RGBA16F,		// 0 - Emissive
					TextureFormat::RGBA,		// 1 - Albedo
					TextureFormat::RGBA,		// 2 - Material
					TextureFormat::RGBA16F,		// 3 - Normal
					TextureFormat::R32UI		// 4 - Entity ID	TODO: remove this from here, this should go into the final buffer
				};
				m_instance->gBuffer->setData(fbcc0);
				
				FrameBufferCreateConfig fbcc1 = {};
				fbcc1.depthTexture = true;
				fbcc1.depthAttachment = TextureFormat::D24S8;
				fbcc1.colorAttachments = {
					TextureFormat::RGBA16F,		// 5 - Lighting
					TextureFormat::RGBA16F,		// 6 - Bright Light
				};
				m_instance->lBuffer->setData(fbcc1);
				
				FrameBufferCreateConfig fbcc2 = {};
				fbcc2.colorAttachments = {
					TextureFormat::RGBA16F,		// 7,8 - Color
				};
				m_instance->pingpongBuffer[0]->setData(fbcc2);
				m_instance->pingpongBuffer[1]->setData(fbcc2);
				
				FrameBufferCreateConfig fbcc3 = {};
				fbcc3.depthAttachment = TextureFormat::D24S8;
				fbcc3.colorAttachments = {
					TextureFormat::RGBA,		// 9 - Color
				};
				m_instance->outBuffer->setData(fbcc3);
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
		u32 v = 0xFFFFFFFFU;
		glClearTexImage(gBuffer->getColorAttachmentID(4), 0, GL_RED_INTEGER, GL_UNSIGNED_INT, &v);

		// Get Geometry Shader then Bind
		Ref<Shader> shader = AssetManager::getShader(geometryShader);
		shader->bind();
		
		// Set the Projection Matrix and View Matrix Uniforms
		shader->SetMat4("P", data.proj);
		shader->SetMat4("V", data.view);
		
		// Process draw commands
		while (!deferredCmdQueue.empty()) {

			// Pop draw command
			DrawCmd drawCmd = deferredCmdQueue.back();
			deferredCmdQueue.pop_back();

			// Discard incomplete geometry
			if (drawCmd.mesh->indices.size() < 3) continue;
			
			// Set the Entity ID and Selected Uniforms
			shader->SetUInt("EntityID", drawCmd.id);

			// Set the Model Matrix Uniform
			mat4 transform = glm::translate(mat4(1.0f), drawCmd.transform.position) * glm::toMat4(drawCmd.transform.orientation) * glm::scale(mat4(1.0f), drawCmd.transform.scale);
			shader->SetMat4("M", transform);

			// Set the Material Uniform
			Ref<Material> material = AssetManager::getMaterial(drawCmd.mesh->material);
			AssetHandle defaultTexture = AssetManager::getDefaultTexture();

			shader->SetFloat("mat.metallic",					material->metallic);
			shader->SetFloat("mat.roughness",					material->roughness);
			shader->SetFloat("mat.opacity",						material->opacity);
			shader->SetFloat("mat.alphaThreshold",				material->alphaThreshold);

			shader->SetBool("mat.hasAlbedoTexture",				static_cast<bool>(defaultTexture != material->albedoTexture));
			shader->SetBool("mat.hasOpacityTexture",			static_cast<bool>(defaultTexture != material->opacityTexture));
			shader->SetBool("mat.hasEmissiveTexture",			static_cast<bool>(defaultTexture != material->emissiveTexture));
			shader->SetBool("mat.hasNormalTexture",				static_cast<bool>(defaultTexture != material->normalTexture));
			shader->SetBool("mat.hasMetallicTexture",			static_cast<bool>(defaultTexture != material->metallicTexture));
			shader->SetBool("mat.hasRoughnessTexture",			static_cast<bool>(defaultTexture != material->roughnessTexture));
			shader->SetBool("mat.hasAmbientOcclusionTexture",	static_cast<bool>(defaultTexture != material->ambientOcclusionTexture));
			
			shader->SetTexture("mat.albedoTexture",				AssetManager::getTexture(material->albedoTexture)->getID(),				0);
			shader->SetTexture("mat.opacityTexture",			AssetManager::getTexture(material->opacityTexture)->getID(),			1);
			shader->SetTexture("mat.emissiveTexture",			AssetManager::getTexture(material->emissiveTexture)->getID(),			2);
			shader->SetTexture("mat.normalTexture",				AssetManager::getTexture(material->normalTexture)->getID(),				3);
			shader->SetTexture("mat.metallicTexture",			AssetManager::getTexture(material->metallicTexture)->getID(),			4);
			shader->SetTexture("mat.roughnessTexture",			AssetManager::getTexture(material->roughnessTexture)->getID(),			5);
			shader->SetTexture("mat.ambientOcclusionTexture",	AssetManager::getTexture(material->ambientOcclusionTexture)->getID(),	6);

			shader->SetVec4("mat.albedoColor",					material->albedoColor);
			shader->SetVec4("mat.emissiveColor",				material->emissiveColor);
			
			// Draw Mesh
			bindVertexArray(drawCmd.mesh->vao);
			glDrawElements(GL_TRIANGLES, static_cast<u32>(drawCmd.mesh->indices.size()), GL_UNSIGNED_INT, (const void*)0);
			unbindVertexArray();
		}
		
		// Unbind the Geometry Buffer
		unbindFrameBuffer();

	}
	void Renderer::LightingPass() {

		ProfileScope("Lighting Pass");
		
		// Bind and Clear Lighting Buffer
		bindFrameBuffer(lBuffer);
		glClearColor(0.0, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Copy depth buffer contents
		bindFrameBuffer(gBuffer, FrameBufferUsage::READ);
		bindFrameBuffer(lBuffer, FrameBufferUsage::WRITE);

		ivec2 size = data.maxBound - data.minBound;
		ivec2 renderSize = size / data.renderDownScale;
		glBlitFramebuffer(0, 0, renderSize.x, renderSize.y, 0, 0, renderSize.x, renderSize.y, GL_DEPTH_BUFFER_BIT, GL_NEAREST);

		// Rebind Lighting Buffer
		bindFrameBuffer(lBuffer);


		// Sort Lights by type (i.e. DIRECT, SPOT, then SPOT). NB: for lights of the same type, `std::sort` isn't guaranteed to place the lights in their origional order, I don't think that'll be a problem tho
		std::sort(lights.begin(), lights.begin() + lightCount, [](const GPULight& a, const GPULight& b) -> bool { return (a.type < b.type); });
		lightSBO->setData(lights.data(), lightCount * sizeof(GPULight));

		glEnable(GL_BLEND);
		glBlendFunc(GL_ONE, GL_ONE);	// enables light accumulation, colors in every invocation

		glEnable(GL_CULL_FACE);
		glFrontFace(GL_CCW);
		glCullFace(GL_BACK);

		glDisable(GL_DEPTH_TEST);

		// ========== DIRECT LIGHTING PASS ==========
		{
			// Get Direct Light Shader then Bind
			Ref<Shader> shader = AssetManager::getShader(directLightShader);
			shader->bind();
			
			// Set Uniforms
			shader->SetVec2("Size", renderSize.x, renderSize.y);
			shader->SetFloat("Near", data.near);
			shader->SetFloat("Far", data.far);
			shader->SetUInt("LightCount", directLightCount);
			
			shader->SetMat4("InvP", glm::inverse(data.proj));
			shader->SetMat4("InvV", glm::inverse(data.view));
			
			// Bind Samplers
			shader->SetTexture("gEmissive",		gBuffer->getColorAttachmentID(0),	0);
			shader->SetTexture("gAlbedo",		gBuffer->getColorAttachmentID(1),	1);
			shader->SetTexture("gMaterial",		gBuffer->getColorAttachmentID(2),	2);
			shader->SetTexture("gNormal",		gBuffer->getColorAttachmentID(3),	3);
			shader->SetTexture("gDepth",		gBuffer->getDepthAttachemntID(),	4);
			
			// Bind lightSBO
			lightSBO->bindBase(0);

			// Draw Fullscreen Quad
			bindVertexArray(quadVAO);
			glDrawElements(GL_TRIANGLES, quadIndexCount, GL_UNSIGNED_INT, (const void*)0);
			unbindVertexArray();
		}

		glEnable(GL_DEPTH_TEST);
		glDepthMask(GL_FALSE);
		glDepthFunc(GL_GEQUAL);

		// ======== POINT-SPOT LIGHTING PASS ========
		{
			// Get Light Volume Shader then Bind
			Ref<Shader> shader = AssetManager::getShader(lightVolumeShader);
			shader->bind();
			
			// Set Uniforms
			shader->SetVec2("Size", renderSize.x, renderSize.y);
			shader->SetFloat("Near", data.near);
			shader->SetFloat("Far", data.far);
			
			shader->SetMat4("P", data.proj);
			shader->SetMat4("V", data.view);
			shader->SetMat4("InvP", glm::inverse(data.proj));
			shader->SetMat4("InvV", glm::inverse(data.view));
			
			// Bind Samplers
			shader->SetTexture("gEmissive",		gBuffer->getColorAttachmentID(0),	0);
			shader->SetTexture("gAlbedo",		gBuffer->getColorAttachmentID(1),	1);
			shader->SetTexture("gMaterial",		gBuffer->getColorAttachmentID(2),	2);
			shader->SetTexture("gNormal",		gBuffer->getColorAttachmentID(3),	3);
			shader->SetTexture("gDepth",		gBuffer->getDepthAttachemntID(),	4);
			
			// Bind lightSBO
			lightSBO->bindBase(0);

			// Draw Light Volume Spheres for `Point Lights` and `Spot Lights`
			for (u32 i = directLightCount; i < lightCount; i++) {
				
				// Set Uniforms
				shader->SetMat4("M", glm::translate(mat4(1.0f), vec3(lights[i].positionW)) * glm::scale(mat4(1.0f), vec3(lights[i].range)));
				shader->SetUInt("LightIndex", i);

				// Draw Sphere Volume Mesh
				bindVertexArray(sphereVAO);
				glDrawElements(GL_TRIANGLES, sphereIndexCount, GL_UNSIGNED_INT, (const void*)0);
				unbindVertexArray();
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

		ivec2 size = data.maxBound - data.minBound;
		ivec2 renderSize = size / data.renderDownScale;
		ivec2 bloomSize = renderSize / data.bloomDownScale;

		// ============================== BLOOM ==============================
		{
			
			ProfileScope("Post Process Pass - BLOOM");

			bool firstIteration = true;
			constexpr u32 amount = 4;
			
			Window::setViewport(bloomSize.x, bloomSize.y);
			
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
				shader->SetVec2("Size", bloomSize.x, bloomSize.y);

				// Bind Sampler (use the Lighting Buffer's bright color texture if this is the first iteration, otherwise use the vertical ping-pong's texture)
				shader->SetTexture("Image", firstIteration ? lBuffer->getColorAttachmentID(1) : pingpongBuffer[0]->getColorAttachmentID(0), 0);

				// Draw Fullscreen Quad
				bindVertexArray(quadVAO);
				glDrawElements(GL_TRIANGLES, quadIndexCount, GL_UNSIGNED_INT, (const void*)0);
				unbindVertexArray();
				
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
				shader->SetVec2("Size", bloomSize.x, bloomSize.y);

				// Bind Sampler (use the horizontal ping-pong's texture)
				shader->SetTexture("Image", pingpongBuffer[1]->getColorAttachmentID(0), 0);
				
				// Draw Fullscreen Quad
				bindVertexArray(quadVAO);
				glDrawElements(GL_TRIANGLES, quadIndexCount, GL_UNSIGNED_INT, (const void*)0);
				unbindVertexArray();
				
				// Unind Ping-Pong Buffer (VERTICAL)
				unbindFrameBuffer();
				


				// Update The "firstIteration" Flag
				if (firstIteration) firstIteration = false;

			}
			
			Window::setViewport(renderSize.x, renderSize.y);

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
			shader->SetVec2("Size", renderSize.x, renderSize.y);

			// Bind Samplers
			shader->SetTexture("HDR", lBuffer->getColorAttachmentID(0), 0);
			shader->SetTexture("Bloom", pingpongBuffer[0]->getColorAttachmentID(0), 1);

			// Draw Fullscreen Quad
			bindVertexArray(quadVAO);
			glDrawElements(GL_TRIANGLES, quadIndexCount, GL_UNSIGNED_INT, (const void*)0);
			unbindVertexArray();
				
			// Unbind Output Buffer
			unbindFrameBuffer();

			glDisable(GL_DEPTH_TEST);

		}

	}

	void Renderer::begin(const FrameData& data) {
		if (!m_instance) return;
		if (m_instance->active) return;

		// Store FrameData
		m_instance->data				= data;
		m_instance->resetSize 			= Window::getViewportSize();

		// Resize FrameBuffers
		ivec2 size = ivec2( data.maxBound.x - data.minBound.x, data.maxBound.y - data.minBound.y );
		ivec2 renderSize = size / data.renderDownScale;
		ivec2 bloomSize = renderSize / data.bloomDownScale;

		m_instance->gBuffer				->tryResize(renderSize.x, renderSize.y);
		m_instance->lBuffer				->tryResize(renderSize.x, renderSize.y);
		m_instance->pingpongBuffer[0]	->tryResize(bloomSize.x, bloomSize.y);
		m_instance->pingpongBuffer[1]	->tryResize(bloomSize.x, bloomSize.y);
		m_instance->outBuffer			->tryResize(renderSize.x, renderSize.y);

		// Set the viewport
		Window::setViewport(renderSize.x, renderSize.y);

		m_instance->active = true;

	}
	void Renderer::end() {
		if (m_instance == nullptr) return;
		if (!m_instance->active) return;
		
		ProfileScope("Renderer Flush");

		m_instance->GeometryPass();
		m_instance->LightingPass();
		m_instance->PostProcessPass();

		/*
		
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
	
		*/
		
		// Reset Viewport size
		Window::setViewport(m_instance->resetSize.x, m_instance->resetSize.y);

		m_instance->active = false;	
	}

	void Renderer::submitLight(Entity e) {
		if (!m_instance || (m_instance->lightCount >= maxLightCount) || !e.HasComponent<LightComponent>()) return;

		// Get the Light's information
		auto& light					= e.GetComponent<LightComponent>();
		auto& transform				= e.GetComponent<TransformComponent>();

		// cull disabled lights. TODO: cull lights with non-visible light volumes
		if (!light.enabled) return;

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
		for (auto& mesh : modelRef->getMeshes()) {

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
		return;
		if (!m_instance) return;
		if ((m_instance->lineVertexCount + 2) >= MAX_LINE_VERTEX_COUNT) return;

		// push line vertices
		m_instance->lineVerts[m_instance->lineVertexCount++] = { s, col };
		m_instance->lineVerts[m_instance->lineVertexCount++] = { e, col };
	}

	std::vector<u32> Renderer::getIDs(i32 x, i32 y, i32 w, i32 h) {
		if (!m_instance) return {};

		bindFrameBuffer(m_instance->gBuffer);

		ivec2 maxB = m_instance->data.maxBound;
		ivec2 minB = m_instance->data.minBound;
		ivec2 size = maxB - minB;

		// early return if the sizes are wrong or the mouse is out of bounds
		if (size.x == 0 || size.y == 0 || x < minB.x || maxB.x < x || y < minB.y || maxB.y < y) {
			unbindFrameBuffer();
			return {};	// TODO: return a proper error or assert
		}

		// compute the rect's left, top, width, and height
		i32 rX = ((size.x == 1) ? minB.x : std::clamp((x - minB.x), 0, (size.x - 1))) / m_instance->data.renderDownScale;
		i32 rY = ((size.y == 1) ? minB.y : std::clamp((maxB.y - y), 0, (size.y - 1))) / m_instance->data.renderDownScale;
		i32 rW = std::clamp(w, 0, (size.x - w + 1));
		i32 rH = std::clamp(h, 0, (size.y - h + 1));

		// read pixels from entity ID color attachment
		u32 count = w * h;
		std::vector<u32> pixels(count, 0u);
		glReadBuffer(GL_COLOR_ATTACHMENT4);
		glReadPixels(rX, rY, rW, rH, GL_RED_INTEGER, GL_UNSIGNED_INT, pixels.data());

		unbindFrameBuffer();

		return pixels;
	}

} // mk