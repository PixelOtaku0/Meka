#pragma once

#include <core.hpp>
#include <asset_base.hpp>

namespace mk {

	class Application;

	// Asset Handle Hash function
	struct AssetHandleHash {
		std::size_t operator()(const AssetHandle& handle) const {
			return handle.id;
		}
	};

	// The Global Asset manager
	class AssetManager {
		friend class Application;
	public:

		// get asset handle using the debug id
		static AssetHandle getHandle(path path);

		static Ref<class Texture> getTexture(AssetHandle handle);		// Get a Ref to the texture asset
		static Ref<class Shader> getShader(AssetHandle handle);			// Get a Ref to the shader asset
		static Ref<class Font> getFont(AssetHandle handle);				// Get a Ref to the font asset
		static Ref<class Model> getModel(AssetHandle handle);			// Get a Ref to the model asset
		static Ref<class Material> getMaterial(AssetHandle handle);		// Get a Ref to the material asset

		// Default
		static AssetView getView(AssetHandle handle);
		static AssetHandle getDefaultTexture();

		// Textures
		static AssetHandle loadTexture(path path, const struct TextureLoadConfig& loadConfig, const struct TextureSettings& settings);
		static AssetHandle makeTexture(path path, const struct TextureCreateConfig& createConfig, const struct TextureSettings& settings);

		// Shaders
		static AssetHandle loadShader(path path);
		static AssetHandle makeShader(path path, const struct ShaderCreateConfig& createConfig);

		// Font
		static AssetHandle loadFont(path path, const struct FontLoadConfig& loadConfig);

		// Model
		static AssetHandle loadModel(path path, const struct ModelLoadConfig& loadConfig);

		// Material
		static AssetHandle makeMaterial(path path, const struct MaterialCreateConfig& createConfig);

	private:
		
		static void Init();
		static void Scan(path projectPath);
		static void Shutdown();
		
		void loadMetadata(path p);



	private:
		AssetManager() = default;
		static AssetManager* m_instance;

		// default asset handles
		AssetHandle m_defaultTexture;

		// asset data
		std::unordered_map<path, AssetHandle> m_assetHandles;
		std::unordered_map<AssetHandle, AssetView, AssetHandleHash> m_assetViews;
	};

} // mk