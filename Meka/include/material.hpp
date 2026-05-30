#pragma once

#include "config.hpp"
#include "asset_base.hpp"

namespace MK {

	struct MaterialCreateConfig {

	};

	// describes how a model should be renderer.
	class Material : public Asset {
	public:

		AssetHandle diffuse;
		AssetHandle specular;
		// AssetHandle shader;
		u32 shininess = 8.0f

		Material() = default;

		static Ref<Material> Create(const MaterialCreateConfig& createConfig);
	};

} // MK