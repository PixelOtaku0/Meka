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
		static AssetHandle getHandle(path path);

		// Textures
		static AssetHandle loadTexture(path path, const struct TextureLoadConfig& loadConfig, const struct TextureSettings& settings);
		static AssetHandle makeTexture(path path, const struct TextureCreateConfig& createConfig, const struct TextureSettings& settings);
		static Ref<class Texture> getTexture(AssetHandle handle);

		// Shaders
		static AssetHandle loadShader(path path, const struct ShaderLoadConfig& loadConfig);			// TODO: Make the "Shader Asset" file type.
		static AssetHandle makeShader(path path, const struct ShaderCreateConfig& createConfig);
		static Ref<class Shader> getShader(AssetHandle handle);

		// Font
		static AssetHandle loadFont(path path, const struct FontLoadConfig& loadConfig);
		static Ref<class Font> getFont(AssetHandle handle);

		// Model
		static AssetHandle loadModel(path path, const struct ModelLoadConfig& loadConfig);
		static Ref<class Model> getModel(AssetHandle handle);

		// Material
		static AssetHandle makeMaterial(path path, const struct MaterialCreateConfig& createConfig);
		static Ref<class Material> getMaterial(AssetHandle handle);

		// Default
		static AssetView getView(AssetHandle handle);
		static AssetHandle getDefaultTexture();
		static AssetHandle getDefaultMaterial();

	private:
		void loadMetadata(path p);

	private:
		AssetManager() = default;
		static AssetManager* m_instance;

		// current available id
		u64 nextProjectId = 1;
		u64 nextProceduralId = UINT32_MAX;

		// default asset handles
		AssetHandle m_defaultTexture;
		AssetHandle m_defaultMaterial;

		// asset data
		std::unordered_map<path, AssetHandle> m_assetHandles;
		std::unordered_map<AssetHandle, AssetView, AssetHandleHash> m_assetViews;
	};

} // MK