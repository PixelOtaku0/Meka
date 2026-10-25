#pragma once

#include <functional>
#include <unordered_set>

#include <core.hpp>
#include <asset_base.hpp>

namespace mk {

	// aliases
	using LoadFn = std::function<Ref<Asset>(const path&)>;	// A function that takes a `const path&` as a parameter and returns a `Ref<Asset>`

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

		// Get the AssetView of an asset using it's AssetHandle
		static AssetView	getView(AssetHandle handle);

		// Get the default texture handle
		static AssetHandle	getDefaultTexture();

		// getX() returns a Ref<X> (where X is an asset) if it is already loaded
		static Ref<Texture>	getTexture(AssetHandle handle);
		static Ref<Shader>	getShader(AssetHandle handle);
		static Ref<Font>	getFont(AssetHandle handle);
		static Ref<Model>	getModel(AssetHandle handle);
		static Ref<Material>getMaterial(AssetHandle handle);

		// loadX() returns an AssetHandle to a Ref<X> (where X is an Asset) after loading it from disk
		static AssetHandle	loadTexture(const path& p, const TextureLoadConfig& loadConfig, const TextureSettings& settings);
		static AssetHandle	loadShader(const path& p);
		static AssetHandle	loadFont(const path& p, const FontLoadConfig& loadConfig);
		static AssetHandle	loadModel(const path& p, const ModelLoadConfig& loadConfig);

		// unloads an Asset that was loaded from disk if it was loaded. NB: if something still holds a Ref to said asset, the asset will stay alive
		static void			unload(AssetHandle handle);

		// makeX() returns an AssetHandle to a Ref<X> (where X is an Asset) after making it (procedural)
		static AssetHandle	makeTexture(const path& name, const TextureCreateConfig& createConfig, const TextureSettings& settings);
		static AssetHandle	makeShader(const path& name, const ShaderCreateConfig& createConfig);
		static AssetHandle	makeMaterial(const path& name, const MaterialCreateConfig& createConfig);

	private:
		static void Init();
		static void Shutdown();

		static void        registerProjectAsset(const path& assetPath, u64 id);
		static AssetHandle addProcedural(const path& name, AssetMetadata::AssetType type, Ref<Asset> asset);
		static AssetHandle loadProjectAsset(const path& p, AssetMetadata::AssetType type, const LoadFn& load);

		static Ref<Asset> getRaw(AssetHandle handle, AssetMetadata::AssetType expected);
		static void       warnOnce(AssetHandle handle, const str& message);

	};

} // mk
