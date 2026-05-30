#pragma once

#include "config.hpp"
#include "asset_base.hpp"

namespace MK {

	// Asset Handle Hash function
	struct AssetHandleHash {
		std::size_t operator()(const AssetHandle& handle) const {
			return handle.id;
		}
	};

	// The Global Asset manager
	class AssetManager {
	public:
		static void Init();
		static void Scan(path projectPath);
		static void Shutdown();

		// get asset handle using the debug id
		static AssetHandle getHandle(str id);

		// Textures
		static AssetHandle loadTexture(str id, const struct TextureLoadConfig& loadConfig, const struct TextureSettings& settings);
		static AssetHandle makeTexture(str id, const struct TextureCreateConfig& createConfig, const struct TextureSettings& settings);
		static Ref<class Texture> getTexture(AssetHandle handle);

		// Shaders
		static AssetHandle loadShader(str id, const struct ShaderLoadConfig& loadConfig);
		static AssetHandle makeShader(str id, const struct ShaderCreateConfig& createConfig);
		static Ref<class Shader> getShader(AssetHandle handle);

		// Font
		static AssetHandle loadFont(str id, const struct FontLoadConfig& loadConfig);
		static Ref<class Font> getFont(AssetHandle handle);

		// Model
		static AssetHandle loadModel(str id, const struct ModelLoadConfig& loadConfig);
		static Ref<class Model> getModel(AssetHandle handle);

		// Material
		static AssetHandle makeMaterial(str id, const struct MaterialCreateConfig& createConfig);
		static Ref<class Material> getMaterial(AssetHandle handle);

		// Default
		static AssetHandle getDefaultTexture();
		static AssetHandle getDefaultMaterial();

	private:
		AssetManager() = default;
		static AssetManager* m_instance;

		// default asset handles
		AssetHandle m_defaultTexture;
		AssetHandle m_defaultMaterial;

		// a map of asset handle to asset metadata + asset.
		std::unordered_map<AssetHandle, AssetView, AssetHandleHash> assetViews;

		// a map of custom string id to asset handle.
		std::unordered_map<str, AssetHandle> assetHandles;								// Custom identifiers to Handles
	};

} // MK