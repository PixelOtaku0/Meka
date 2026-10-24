
#include <algorithm>
#include <cctype>
#include <filesystem>

#include <systems/assetManager.hpp>
#include <systems/projectManager.hpp>

#include <utils.hpp>
#include <graphics/texture.hpp>
#include <graphics/shader.hpp>
#include <font.hpp>
#include <model.hpp>

#include <yaml-cpp/yaml.h>

namespace mk {

	// ========================================================================================================	//
	//                                               STATIC DATA                                                //
	// ======================================================================================================== //

	namespace {

		// aliases
		using AssetType = AssetMetadata::AssetType;
		using AssetState = AssetMetadata::AssetState;
		using AssetSource = AssetMetadata::AssetSource;

		// The asset manager's static state
		struct State {

			b8 initialized = false;													// has the asset manager been initialized???

			// default asset handles
			AssetHandle defaultTexture;												// 1x1 white
			AssetHandle missingTexture;												// magenta/black checkerboard

			// asset data
			std::unordered_map<str, AssetHandle> assetHandles;						// normalized path (or name) -> handle
			std::unordered_map<AssetHandle, AssetView, AssetHandleHash> assetViews;	// handle -> metadata + the asset itself
			std::unordered_set<u64> warned;											// handles we already printed a warning for (so we don't spam every frame)

		};

		// Returns the asset manager's static state
		State& state() {
			static State s;
			return s;
		}

		// Is the asset manager initialized???
		bool initialized() {
			return state().initialized;
		}

		// The type of an asset is decided by its file extension (".PNG" and ".png" are the same).
		static AssetType typeFromExtension(const path& p) {

			// get the file extension then make it lower case
			str ext = p.extension().string();
			std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

			// maps file extensions to an asset type.
			static std::unordered_map<str, AssetType> extToType = {

				// supported texture types
				{ ".png",  AssetType::TEXTURE },
				{ ".jpg",  AssetType::TEXTURE },
				{ ".jpeg", AssetType::TEXTURE },
				{ ".bmp",  AssetType::TEXTURE },
				{ ".tga",  AssetType::TEXTURE },
				{ ".webp", AssetType::TEXTURE },
				// NB: ".hdr" is NOT here on purpose. stb_image's 8-bit loader would squash the HDR range. Add it once you have a float texture loader (needed for IBL).

				// supported model types
				{ ".obj",  AssetType::MODEL },		// Wavefront
				{ ".fbx",  AssetType::MODEL },		// FBX
				{ ".gltf", AssetType::MODEL },		// glTF 2.0 non-binary
				{ ".glb",  AssetType::MODEL },		// glTF 2.0 binary

				// supported font types
				{ ".ttf",  AssetType::FONT },

				// material types
				{ ".mat",  AssetType::MATERIAL },

				// shader types
				{ ".mksa", AssetType::SHADER },
			};

			// return the AssetType (default to AssetType::OTHER)
			auto it = extToType.find(ext);
			return (it != extToType.end()) ? it->second : AssetType::OTHER;
		}

		// The key (really just the path) used in `assetHandles`. ALWAYS build keys with this function, so "a/./b.png", "a\\b.png" and "a/b.png" all mean the same thing.
		static str makeKey(const path& p) {
			return p.lexically_normal().generic_string();
		}

		// Returns the path to the corresponding ".meta" file (i.e. "rock.png" -> "rock.png.meta")
		static path metaPathOf(const path& assetPath) {
			path meta = assetPath;
			meta += ".meta";
			return meta;
		}

		// Read the ID out of a ".meta" file. Returns false if the file is missing, broken, or has no valid ID.
		static bool readMeta(const path& metaPath, u64& id) {
			if (!std::filesystem::exists(metaPath)) return false;

			try {
				YAML::Node node = YAML::LoadFile(metaPath.string());
				if (!node["id"]) return false;

				id = node["id"].as<u64>();
				return id != 0;
			}
			catch (const YAML::Exception& e) {
				MK_ERROR("AssetManager", "could not read '{}': {}", metaPath.string(), e.what());
				return false;
			}
		}

		// Write a ".meta" file. (Later this is where the asset's import settings will go.)
		static void writeMeta(const path& metaPath, u64 id) {
			YAML::Emitter emitter;
			emitter << YAML::BeginMap;
			emitter << YAML::Key << "version" << YAML::Value << 1;
			emitter << YAML::Key << "id" << YAML::Value << id;
			emitter << YAML::EndMap;
			writeF(metaPath.string(), emitter.c_str());
		}
	}

	// ========================================================================================================	//
	//                                            ASSET MANAGER STUFF                                           //
	// ======================================================================================================== //

	void AssetManager::Init() {
		if (initialized()) return;
		auto& s = state();
		s.initialized = true;


		// Both default textures are tiny, so they use NEAREST filtering.
		TextureSettings settings = {};
		settings.MAG_FILTER = TextureMagFilter::NEAREST;
		settings.MIN_FILTER = TextureMinFilter::NEAREST;

		// Default texture: 1x1 white. Used for every material slot that has no texture
		TextureCreateConfig whiteConfig = {};
		whiteConfig.Width = 1;
		whiteConfig.Height = 1;
		whiteConfig.Format = TextureFormat::RGBA;

		std::vector<u8> whitePixels = { 0xff, 0xff, 0xff, 0xff };
		s.defaultTexture = makeTexture("Engine/DefaultTexture", whiteConfig, settings);
		getTexture(s.defaultTexture)->SetPixelData(whitePixels);

		// Missing texture: 2x2 magenta/black checkerboard
		TextureCreateConfig checkerConfig = {};
		checkerConfig.Width = 2;
		checkerConfig.Height = 2;
		checkerConfig.Format = TextureFormat::RGBA;

		std::vector<u8> checkerPixels = {
			0xff, 0x00, 0xff, 0xff,		0x00, 0x00, 0x00, 0xff,
			0x00, 0x00, 0x00, 0xff,		0xff, 0x00, 0xff, 0xff,
		};
		s.missingTexture = makeTexture("Engine/MissingTexture", checkerConfig, settings);
		getTexture(s.missingTexture)->SetPixelData(checkerPixels);


		// Scan the project in order to generate the ".meta" files and create the asset views
		scanProject();
	}

	void AssetManager::Shutdown() {
		if (!initialized()) return;
		auto& s = state();
		s.initialized = false;

		/* NB:
		*	Since the assets are heap allocated and I stored a Ref<Asset> in the AssetViews, clearing the maps effectively
		*	just decreases the reference counts on all the assets. The actual deletion logic should therefore be written in
		*	the specific Asset's destructor. Also, by the time the asset manager is "Shutdown", I'm assuming all the Application's
		*	LayerStack has been cleared and that there are no assets being referenced by the user. The same goes for the Engine
		*	Assets, Subsystems like the Renderer should be "Shutdown" before the AssetManager and waaay before the Window (GLFW & OpenGL)
		*	so that the Engine Assets are also destroyed properly.
		*/
		s.assetHandles.clear();
		s.assetViews.clear();
		s.warned.clear();
	}


	// ============================================================================================
	//  SCANNING THE PROJECT FOLDER
	// ============================================================================================

	void AssetManager::registerProjectAsset(const path& assetPath, u64 id) {
		if (!initialized()) return;
		auto& s = state();

		AssetHandle handle = { id };
		s.assetHandles[makeKey(assetPath)] = handle;
		s.assetViews[handle].metadata = { AssetSource::PROJECT, AssetState::UNLOADED, typeFromExtension(assetPath), assetPath };
	}

	void AssetManager::scanProject() {
		if (!initialized()) return;
		auto& s = state();

		// get the project's root directory from the project manager
		path root = ProjectManager::getProjectPath();

		// Step 1: collect every supported file. We do this BEFORE touching anything, because step 3 writes
		// new ".meta" files, and changing a folder while iterating over it is unreliable.
		std::vector<path> files;
		std::error_code ec;
		for (const auto& entry : std::filesystem::recursive_directory_iterator(root, ec)) {
			if (!entry.is_regular_file()) continue;
			if (typeFromExtension(entry.path()) == AssetType::OTHER) continue;
			files.push_back(entry.path());
		}
		if (ec) MK_WARN("AssetManager", "could not fully scan '{}': {}", root.string(), ec.message());

		// Step 2: register everything that already has a valid ".meta" file with an unused ID.
		std::vector<path> needsMeta;
		for (const path& assetPath : files) {

			// already registered (Scan was called twice), leave it alone
			if (s.assetHandles.count(makeKey(assetPath))) continue;

			u64 id = 0;
			if (readMeta(metaPathOf(assetPath), id) && s.assetViews.count(AssetHandle{ id }) == 0) {
				registerProjectAsset(assetPath, id);
				ProjectManager::reserveProjectID(id);		// make sure we never hand this ID out again
			}
			else {
				needsMeta.push_back(assetPath);				// no .meta, a broken one, or its ID is already used (e.g. the file + its .meta were copy-pasted)
			}
		}

		// Step 3: give everything else a brand new ID.
		// This happens AFTER step 2, so a new ID can never collide with an ID that is already stored in some other file's .meta.
		for (const path& assetPath : needsMeta) {
			path metaPath = metaPathOf(assetPath);
			if (std::filesystem::exists(metaPath)) MK_WARN("AssetManager", "'{}' has an invalid or duplicate ID, assigning a new one", metaPath.string());

			u64 id = ProjectManager::allocateProjectID();
			writeMeta(metaPath, id);
			registerProjectAsset(assetPath, id);
		}

		// Save the project's ID counter now, so a crash can't make us reuse the IDs we just handed out.
		if (!needsMeta.empty()) ProjectManager::sync();
	}


	// ============================================================================================
	//  LOOKUP
	// ============================================================================================

	AssetHandle AssetManager::getHandle(const path& p) {
		if (!initialized()) return {};
		auto& s = state();

		auto it = s.assetHandles.find(makeKey(p));
		return (it != s.assetHandles.end()) ? it->second : AssetHandle{};
	}

	AssetView AssetManager::getView(AssetHandle handle) {
		if (!initialized()) return {};
		auto& s = state();

		auto it = s.assetViews.find(handle);
		if (it == s.assetViews.end()) return {};
		return it->second;
	}

	AssetHandle AssetManager::getDefaultTexture() {
		if (!initialized()) return {};
		auto& s = state();
		return s.defaultTexture;
	}

	void AssetManager::warnOnce(AssetHandle handle, const str& message) {
		if (!initialized()) return;
		auto& s = state();
		if (!s.warned.insert(handle.id).second) return;		// we already warned about this one

		MK_INFO("AssetManager", "{} (handle {})", message, handle.id);
	}

	// The function behind all the getX() functions
	Ref<Asset> AssetManager::getRaw(AssetHandle handle, AssetType expected) {
		if (!initialized()) return nullptr;
		auto& s = state();

		// use the asset handle to get the asset view
		auto it = s.assetViews.find(handle);
		if (it == s.assetViews.end()) {
			warnOnce(handle, "unknown asset handle");
			return nullptr;
		}

		// check if the asset in the view is of the expected type
		const AssetView& view = it->second;
		if (view.metadata.type != expected) {
			warnOnce(handle, "asset '" + view.metadata.path.string() + "' was requested as the wrong type");
			return nullptr;
		}

		// check if the asset in the view has been loaded yet
		if (!view.asset) {
			warnOnce(handle, "asset '" + view.metadata.path.string() + "' is not loaded");
			return nullptr;
		}

		// return the raw pointer of the asset
		return view.asset;
	}

	Ref<Texture> AssetManager::getTexture(AssetHandle handle) {
		if (!initialized()) return nullptr;
		auto& s = state();

		// Get the raw asset Ref
		Ref<Asset> asset = getRaw(handle, AssetType::TEXTURE);

		// If the the raw asset Ref is null, return the missing texture Ref
		if (!asset) asset = getRaw(s.missingTexture, AssetType::TEXTURE);

		// cast to the appropriate type and return
		return std::static_pointer_cast<Texture>(asset);
	}
	Ref<Shader> AssetManager::getShader(AssetHandle handle) {
		return std::static_pointer_cast<Shader>(getRaw(handle, AssetType::SHADER));
	}
	Ref<Font> AssetManager::getFont(AssetHandle handle) {
		return std::static_pointer_cast<Font>(getRaw(handle, AssetType::FONT));
	}
	Ref<Model> AssetManager::getModel(AssetHandle handle) {
		return std::static_pointer_cast<Model>(getRaw(handle, AssetType::MODEL));
	}
	Ref<Material> AssetManager::getMaterial(AssetHandle handle) {
		return std::static_pointer_cast<Material>(getRaw(handle, AssetType::MATERIAL));
	}


	// ============================================================================================
	//  PROJECT ASSETS (files)
	// ============================================================================================

	// The function behind all the loadX() functions
	AssetHandle AssetManager::loadProjectAsset(const path& p, AssetType type, const LoadFn& load) {
		if (!initialized()) return {};
		auto& s = state();

		// get the asset handle using the key/path
		AssetHandle handle = getHandle(p);
		if (!handle) {
			MK_ERROR("AssetManager", "'{}' is not a known project asset (is it inside the project folder?)", p.string());
			return {};
		}

		// get the asset view using the asset handle
		AssetView& view = s.assetViews[handle];
		if (view.metadata.type != type) {
			MK_ERROR("AssetManager", "'{}' is not the type of asset you tried to load it as", p.string());
			return {};
		}

		// if the asset has already been loaded, return the asset handle
		if (view.metadata.state == AssetState::LOADED) return handle;

		// if the asset has not been loaded, load the asset
		view.asset = load(view.metadata.path);
		if (!view.asset) {
			MK_ERROR("AssetManager", "failed to load '{}'", p.string());
			return {};
		}

		// once the asset has been loaded, update it's state
		view.asset->m_handle = handle;
		view.metadata.state = AssetState::LOADED;

		// return the handle
		return handle;
	}

	AssetHandle AssetManager::loadTexture(const path& p, const TextureLoadConfig& loadConfig, const TextureSettings& settings) {
		if (!initialized()) return {};
		auto& s = state();

		// A texture decoded from memory (e.g. an image embedded in a .glb) has no file of its own,
		// so it is registered by NAME like a procedural asset. The name MUST be unique per image, e.g. "hero.glb#0", "hero.glb#1".
		if (loadConfig.type == TextureLoadType::MEMORY) {
			if (AssetHandle existing = getHandle(p)) return existing;
			return addProcedural(p, AssetType::TEXTURE, Texture::Load(p, loadConfig, settings));
		}

		// load and return the texture
		return loadProjectAsset(p, AssetType::TEXTURE, [&](const path& file) { return Texture::Load(file, loadConfig, settings); });
	}

	AssetHandle AssetManager::loadShader(const path& p) {
		return loadProjectAsset(p, AssetType::SHADER, [](const path& file) { return Shader::Load(file); });
	}

	AssetHandle AssetManager::loadFont(const path& p, const FontLoadConfig& loadConfig) {
		return loadProjectAsset(p, AssetType::FONT, [&](const path& file) { return Font::Load(file, loadConfig); });
	}

	AssetHandle AssetManager::loadModel(const path& p, const ModelLoadConfig& loadConfig) {
		return loadProjectAsset(p, AssetType::MODEL, [&](const path& file) { return Model::Load(file, loadConfig); });
	}

	void AssetManager::unload(AssetHandle handle) {
		if (!initialized()) return;
		auto& s = state();

		// get the view
		auto it = s.assetViews.find(handle);
		if (it == s.assetViews.end()) return;

		// Only project assets can be loaded again. Procedural assets only exist in memory, so dropping them would lose them forever.
		if (it->second.metadata.source != AssetSource::PROJECT) return;

		// NB: if somebody else still holds a Ref to the asset it stays alive until they let go.
		it->second.asset.reset();
		it->second.metadata.state = AssetState::UNLOADED;
	}


	// ============================================================================================
	//  PROCEDURAL ASSETS (created from code)
	// ============================================================================================

	// The function behind all the makeX() functions
	AssetHandle AssetManager::addProcedural(const path& name, AssetType type, Ref<Asset> asset) {
		if (!initialized()) return {};
		auto& s = state();

		// make the key from the path then allocate an asset ID
		str key = makeKey(name);
		AssetHandle handle = { ProjectManager::allocateProceduralID() };
		MK_ASSERT((s.assetViews.find(handle) == s.assetViews.end()), "AssetManager", "asset ID collision for '{}'", key);

		// update the asset's state
		asset->m_handle = handle;

		// generate the asset view
		AssetMetadata metadata = { AssetSource::PROCEDURAL, AssetState::LOADED, type, name.lexically_normal() };
		s.assetHandles[key] = handle;
		s.assetViews[handle] = { metadata, asset };

		// return the handle
		return handle;
	}

	AssetHandle AssetManager::makeTexture(const path& name, const TextureCreateConfig& createConfig, const TextureSettings& settings) {
		if (!initialized()) return {};
		auto& s = state();

		// reuse an asset handle if it already exists
		if (AssetHandle existing = getHandle(name)) {
			MK_INFO("AssetManager", "'{}' already exists, reusing it", name.string());
			return existing;
		}
		return addProcedural(name, AssetType::TEXTURE, Texture::Create(createConfig, settings));
	}

	AssetHandle AssetManager::makeShader(const path& name, const ShaderCreateConfig& createConfig) {
		if (!initialized()) return {};
		auto& s = state();

		if (AssetHandle existing = getHandle(name)) {
			MK_INFO("AssetManager", "'{}' already exists, reusing it", name.string());
			return existing;
		}
		return addProcedural(name, AssetType::SHADER, Shader::Create(name.lexically_normal(), createConfig));
	}

	AssetHandle AssetManager::makeMaterial(const path& name, const MaterialCreateConfig& createConfig) {
		if (!initialized()) return {};
		auto& s = state();

		if (AssetHandle existing = getHandle(name)) {
			MK_INFO("AssetManager", "'{}' already exists, reusing it", name.string());
			return existing;
		}
		return addProcedural(name, AssetType::MATERIAL, Material::Create(createConfig));
	}

} // mk
