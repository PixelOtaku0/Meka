#include <material.hpp>

namespace MK {


	Ref<Material> Material::Create(const MaterialCreateConfig& createConfig) {
		Ref<Material> material = MakeRef<Material>();

		material->reflectance			= createConfig.reflectance;
		material->opacity				= createConfig.opacity;
		material->specularPower 		= createConfig.specularPower;
		material->IQR					= createConfig.IQR;

		material->bumpIntensity 		= createConfig.bumpIntensity;
		material->specularScale 		= createConfig.specularScale;
		material->alphaThreshold		= createConfig.alphaThreshold;

		material->ambientTexture		= createConfig.ambientTexture;
		material->emissiveTexture		= createConfig.emissiveTexture;
		material->diffuseTexture		= createConfig.diffuseTexture;
		material->specularTexture		= createConfig.specularTexture;
		material->specularPowerTexture	= createConfig.specularPowerTexture;

		material->normalTexture			= createConfig.normalTexture;
		material->bumpTexture			= createConfig.bumpTexture;
		material->opacityTexture		= createConfig.opacityTexture;
		
		material->shader				= createConfig.shader;

		material->ambientColor			= createConfig.ambientColor;
		material->emissiveColor			= createConfig.emissiveColor;
		material->diffuseColor			= createConfig.diffuseColor;
		material->specularColor			= createConfig.specularColor;

		return material;
	}

} // MK