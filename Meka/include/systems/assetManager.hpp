#pragma once

#include <functional>
#include <unordered_set>

#include <core.hpp>
#include <asset_base.hpp>

namespace mk {

	// forward declarations
	class Application;
	class Texture;
	class Shader;
	class Font;
	class Model;
	class Material;
	struct TextureLoadConfig;
	struct TextureCreateConfig;
	struct TextureSettings;
	struct ShaderCreateConfig;
	struct FontLoadConfig;
	struct ModelLoadConfig;
	struct MaterialCreateConfig;

	// Asset Handle Hash function
	struct AssetHandleHash {
		std::size_t operator()(const AssetHandle& handle) const {
			return handle.id;
		}
	};

	//The Global Asset manager.
	class AssetManager {
		friend class Application;
	public:

		// Scan the project folder and while doing so, generate the ".meta" files for supported asset files and create the asset views
		static void        scanProject();

		// Get the handle of an asset from its path (or name, for procedural assets). Returns an empty handle if there is none.
		static AssetHandle	getHandle(const path& p);

		static AssetView	getView(AssetHandle handle);
		static AssetHandle	getDefaultTexture();

		static Ref<Texture>	getTexture(AssetHandle handle);
		static Ref<Shader>	getShader(AssetHandle handle);
		static Ref<Font>	getFont(AssetHandle handle);
		static Ref<Model>	getModel(AssetHandle handle);
		static Ref<Material>getMaterial(AssetHandle handle);

		static AssetHandle	loadTexture(const path& p, const TextureLoadConfig& loadConfig, const TextureSettings& settings);
		static AssetHandle	loadShader(const path& p);
		static AssetHandle	loadFont(const path& p, const FontLoadConfig& loadConfig);
		static AssetHandle	loadModel(const path& p, const ModelLoadConfig& loadConfig);

		static void			unload(AssetHandle handle);

		static AssetHandle	makeTexture(const path& name, const TextureCreateConfig& createConfig, const TextureSettings& settings);
		static AssetHandle	makeShader(const path& name, const ShaderCreateConfig& createConfig);
		static AssetHandle	makeMaterial(const path& name, const MaterialCreateConfig& createConfig);

	private:

		// A function that knows how to load one kind of asset from a file.
		using LoadFn = std::function<Ref<Asset>(const path& file)>;

		static void        registerProjectAsset(const path& assetPath, u64 id);
		static AssetHandle addProcedural(const path& name, AssetMetadata::AssetType type, Ref<Asset> asset);
		static AssetHandle loadProjectAsset(const path& p, AssetMetadata::AssetType type, const LoadFn& load);

		static Ref<Asset> getRaw(AssetHandle handle, AssetMetadata::AssetType expected);
		static void       warnOnce(AssetHandle handle, const str& message);

	private:
		static void Init();
		static void Shutdown();

	};

} // mk
