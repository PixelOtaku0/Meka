#pragma once

#include "config.hpp"
#include "asset_base.hpp"

namespace MK {

	struct MaterialCreateConfig {
		AssetHandle diffuse;
		AssetHandle specular;
		AssetHandle shader;
		u32 shininess = 0.0f;
	};

	// describes how a model should be renderer.
	class Material : public Asset {
	public:
		Material() = default;
		static Ref<Material> Create(const MaterialCreateConfig& createConfig);

		AssetHandle& getDiffuse();
		AssetHandle& getSpecular();
		AssetHandle& getShader();
		u32& getShininess();

	private:
		AssetHandle diffuse;
		AssetHandle specular;
		AssetHandle shader;
		u32 shininess = 0.0f;
	};

} // MK