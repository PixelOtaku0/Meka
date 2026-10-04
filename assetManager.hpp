#pragma once

#include <functional>
#include <unordered_set>

#include <core.hpp>
#include <asset_base.hpp>

namespace mk {

	class Application;

	// Forward declarations, so this header doesn't have to include every asset type.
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

	/*
	The Global Asset manager.

	It knows about two kinds of assets:

	  PROJECT assets    - files in the project folder (rock.png, hero.glb, ...). Every file has a sidecar
	                      `rock.png.meta` file that stores its ID. `Scan()` registers them as UNLOADED,
	                      `loadX()` actually loads them.

	  PROCEDURAL assets - created from code (`makeX()`), for example the engine's built-in shaders.
	                      They are registered by NAME and their ID is a hash of that name, so the same name
	                      gives the same ID every time the engine runs.

	Everything is looked up through an `AssetHandle` (just an ID number).
	*/
	class AssetManager {
		friend class Application;
	public:

		// Get the handle of an asset from its path (or name, for procedural assets). Returns an empty handle if there is none.
		static AssetHandle getHandle(const path& p);

		static AssetView getView(AssetHandle handle);
		static AssetHandle getDefaultTexture();

		static Ref<Texture>  getTexture(AssetHandle handle);
		static Ref<Shader>   getShader(AssetHandle handle);
		static Ref<Font>     getFont(AssetHandle handle);
		static Ref<Model>    getModel(AssetHandle handle);
		static Ref<Material> getMaterial(AssetHandle handle);

		static AssetHandle loadTexture(const path& p, const TextureLoadConfig& loadConfig, const TextureSettings& settings);
		static AssetHandle loadShader(const path& p);
		static AssetHandle loadFont(const path& p, const FontLoadConfig& loadConfig);
		static AssetHandle loadModel(const path& p, const ModelLoadConfig& loadConfig);

		static void unload(AssetHandle handle);

		static AssetHandle makeTexture(const path& name, const TextureCreateConfig& createConfig, const TextureSettings& settings);
		static AssetHandle makeShader(const path& name, const ShaderCreateConfig& createConfig);
		static AssetHandle makeMaterial(const path& name, const MaterialCreateConfig& createConfig);

	private:
		static void Init();
		static void Scan(const path& projectPath);
		static void Shutdown();

		// A function that knows how to load one kind of asset from a file.
		using LoadFn = std::function<Ref<Asset>(const path& file)>;

		void        scanProject(const path& root);
		void        registerProjectAsset(const path& assetPath, u64 id);
		AssetHandle addProcedural(const path& name, AssetMetadata::AssetType type, Ref<Asset> asset);
		AssetHandle loadProjectAsset(const path& p, AssetMetadata::AssetType type, const LoadFn& load);

		static Ref<Asset> getRaw(AssetHandle handle, AssetMetadata::AssetType expected);
		static void       warnOnce(AssetHandle handle, const std::string& message);

	private:
		AssetManager() = default;
		static AssetManager* m_instance;

		// default asset handles
		AssetHandle m_defaultTexture;		// 1x1 white
		AssetHandle m_missingTexture;		// magenta/black checkerboard

		// asset data
		std::unordered_map<std::string, AssetHandle> m_assetHandles;						// normalized path (or name) -> handle
		std::unordered_map<AssetHandle, AssetView, AssetHandleHash> m_assetViews;			// handle -> metadata + the asset itself

		std::unordered_set<u64> m_warned;													// handles we already printed a warning for (so we don't spam every frame)
	};

} // mk
