#include <material.hpp>

namespace MK {


	Ref<Material> Material::Create(const MaterialCreateConfig& createConfig) {
		Ref<Material> material = MakeRef<Material>();
		material->diffuse = createConfig.diffuse;
		material->specular = createConfig.specular;
		material->shader = createConfig.shader;
		material->shininess = createConfig.shininess;
		return material;
	}

	AssetHandle& Material::getDiffuse() {
		return diffuse;
	}
	AssetHandle& Material::getSpecular() {
		return specular;
	}
	AssetHandle& Material::getShader() {
		return shader;
	}
	f32& Material::getShininess() {
		return shininess;
	}

} // MK