#pragma once

#include "core.hpp"
#include "asset_base.hpp"

namespace MK {

	struct MaterialCreateConfig {
		f32 reflectance = 0.0f;
		f32 opacity = 0.0f;
		f32 specularPower = 0.0f;
		f32 IQR = 1.0f;

		f32 bumpIntensity = 0.0f;
		f32 specularScale = 0.0f;
		f32 alphaThreshold = 0.0f;

		AssetHandle ambientTexture = {};
		AssetHandle emissiveTexture = {};
		AssetHandle diffuseTexture = {};
		AssetHandle specularTexture = {};
		AssetHandle specularPowerTexture = {};

		AssetHandle normalTexture = {};
		AssetHandle bumpTexture = {};
		AssetHandle opacityTexture = {};
		
		AssetHandle shader;

		vec4 ambientColor = vec4(0.0f);
		vec4 emissiveColor = vec4(0.0f);
		vec4 diffuseColor = vec4(0.0f);
		vec4 specularColor = vec4(0.0f);
	};

	/*
	This contains settings for how a mesh should be drawn
	*/
	class Material : public Asset {
	public:
		
		f32 reflectance = 0.0f;
		f32 opacity = 0.0f;
		f32 specularPower = 0.0f;
		f32 IQR = 1.0f;

		f32 bumpIntensity = 0.0f;
		f32 specularScale = 0.0f;
		f32 alphaThreshold = 0.0f;

		AssetHandle ambientTexture = {};
		AssetHandle emissiveTexture = {};
		AssetHandle diffuseTexture = {};
		AssetHandle specularTexture = {};
		AssetHandle specularPowerTexture = {};

		AssetHandle normalTexture = {};
		AssetHandle bumpTexture = {};
		AssetHandle opacityTexture = {};
		
		AssetHandle shader;

		vec4 ambientColor = vec4(0.0f);
		vec4 emissiveColor = vec4(0.0f);
		vec4 diffuseColor = vec4(0.0f);
		vec4 specularColor = vec4(0.0f);
		
		Material() = default;
		static Ref<Material> Create(const MaterialCreateConfig& createConfig);

	};

} // MK