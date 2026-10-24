#include <algorithm>
#include <cctype>
#include <filesystem>

#include <utils.hpp>
#include <graphics/texture.hpp>
#include <graphics/shader.hpp>
#include <font.hpp>
#include <model.hpp>
#include <systems/projectManager.hpp>
#include <systems/assetManager.hpp>

#include <yaml-cpp/yaml.h>

namespace mk {

	// ========================================================================================================	//
	//                                               STATIC DATA                                                //
	// ======================================================================================================== //

	namespace {

		using AssetType = AssetMetadata::AssetType;
		using AssetState = AssetMetadata::AssetState;
		using AssetSource = AssetMetadata::AssetSource;

		// The asset manager's static state
		struct State {

			b8 initialized = false;					// has the asset manager been initialized???

		// default asset handles
			AssetHandle m_defaultTexture;		// 1x1 white
			AssetHandle m_missingTexture;		// magenta/black checkerboard

			// asset data
			std::unordered_map<std::string, AssetHandle> m_assetHandles;						// normalized path (or name) -> handle
			std::unordered_map<AssetHandle, AssetView, AssetHandleHash> m_assetViews;			// handle -> metadata + the asset itself

			std::unordered_set<u64> m_warned;													// handles we already printed a warning for (so we don't spam every frame)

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
	}

	// ========================================================================================================	//
	//                                            ASSET MANAGER STUFF                                           //
	// ======================================================================================================== //


	AssetManager* AssetManager::m_instance = nullptr;


	// maps file extensions (lowercase!) to an asset type.
	static std::unordered_map<std::string, AssetType> extToType = {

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

	// The type of an asset is decided by its file extension (".PNG" and ".png" are the same).
	static AssetType typeFromExtension(const path& p) {
		std::string ext = p.extension().string();
		std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

		auto it = extToType.find(ext);
		return (it != extToType.end()) ? it->second : AssetType::OTHER;
	}

	// The key used in `m_assetHandles`. ALWAYS build keys with this function, so "a/./b.png", "a\\b.png" and "a/b.png" all mean the same thing.
	static std::string makeKey(const path& p) {
		return p.lexically_normal().generic_string();
	}

	// Procedural assets get their ID from their name, so they have the same ID every time the engine runs
	// (this matters as soon as something saves a handle to them, e.g. a material that points at "Engine/DefaultTexture").
	// The top bit is always set, so these IDs can never overlap with project IDs (which count up from 1 << 32).
	static u64 hashName(const std::string& name) {
		u64 hash = 14695981039346656037ULL;			// FNV-1a
		for (unsigned char c : name) {
			hash ^= c;
			hash *= 1099511628211ULL;
		}
		return hash | (1ULL << 63);
	}

	// "rock.png" -> "rock.png.meta"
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


	// ============================================================================================
	//  INIT / SHUTDOWN
	// ============================================================================================

	void AssetManager::Init() {
		if (m_instance != nullptr) return;
		m_instance = new AssetManager();

		// Both default textures are tiny, so they use NEAREST filtering.
		TextureSettings settings = {};
		settings.MAG_FILTER = TextureMagFilter::NEAREST;
		settings.MIN_FILTER = TextureMinFilter::NEAREST;

		// ---------- Default texture: 1x1 white. Used for every material slot that has no texture. ----------
		TextureCreateConfig whiteConfig = {};
		whiteConfig.Width = 1;
		whiteConfig.Height = 1;
		whiteConfig.Format = TextureFormat::RGBA;

		std::vector<u8> whitePixels = { 0xff, 0xff, 0xff, 0xff };
		m_instance->m_defaultTexture = makeTexture("Engine/DefaultTexture", whiteConfig, settings);
		getTexture(m_instance->m_defaultTexture)->SetPixelData(whitePixels);

		// ---------- Missing texture: 2x2 magenta/black checkerboard. ----------
		// getTexture() returns this when a handle is unknown or not loaded, so a mistake shows up on screen instead of crashing.
		TextureCreateConfig checkerConfig = {};
		checkerConfig.Width = 2;
		checkerConfig.Height = 2;
		checkerConfig.Format = TextureFormat::RGBA;

		std::vector<u8> checkerPixels = {
			0xff, 0x00, 0xff, 0xff,		0x00, 0x00, 0x00, 0xff,
			0x00, 0x00, 0x00, 0xff,		0xff, 0x00, 0xff, 0xff,
		};
		m_instance->m_missingTexture = makeTexture("Engine/MissingTexture", checkerConfig, settings);
		getTexture(m_instance->m_missingTexture)->SetPixelData(checkerPixels);
	}

	void AssetManager::Scan(const path& projectPath) {
		if (m_instance == nullptr) return;
		m_instance->scanProject(projectPath);
	}

	void AssetManager::Shutdown() {
		if (m_instance != nullptr) {
			delete m_instance;
			m_instance = nullptr;
		}
	}


	// ============================================================================================
	//  SCANNING THE PROJECT FOLDER
	// ============================================================================================

	void AssetManager::registerProjectAsset(const path& assetPath, u64 id) {
		AssetHandle handle = { id };
		m_assetHandles[makeKey(assetPath)] = handle;
		m_assetViews[handle].metadata = { AssetSource::PROJECT, AssetState::UNLOADED, typeFromExtension(assetPath), assetPath };
	}

	void AssetManager::scanProject(const path& root) {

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
			if (m_assetHandles.count(makeKey(assetPath))) continue;

			u64 id = 0;
			if (readMeta(metaPathOf(assetPath), id) && m_assetViews.count(AssetHandle{ id }) == 0) {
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
		if (!m_instance) return {};

		auto it = m_instance->m_assetHandles.find(makeKey(p));
		return (it != m_instance->m_assetHandles.end()) ? it->second : AssetHandle{};
	}

	AssetView AssetManager::getView(AssetHandle handle) {
		if (!m_instance) return {};

		auto it = m_instance->m_assetViews.find(handle);
		if (it == m_instance->m_assetViews.end()) return {};
		return it->second;
	}

	AssetHandle AssetManager::getDefaultTexture() {
		if (m_instance) return m_instance->m_defaultTexture;
		return {};
	}

	void AssetManager::warnOnce(AssetHandle handle, const std::string& message) {
		if (!m_instance) return;
		if (!m_instance->m_warned.insert(handle.id).second) return;		// we already warned about this one

		MK_INFO("AssetManager", "{} (handle {})", message, handle.id);
	}

	// The one function behind all the getX() functions: find the asset, check its type, make sure it's loaded.
	Ref<Asset> AssetManager::getRaw(AssetHandle handle, AssetType expected) {
		if (!m_instance) return nullptr;

		auto it = m_instance->m_assetViews.find(handle);
		if (it == m_instance->m_assetViews.end()) {
			warnOnce(handle, "unknown asset handle");
			return nullptr;
		}

		const AssetView& view = it->second;
		if (view.metadata.type != expected) {
			warnOnce(handle, "asset '" + view.metadata.path.string() + "' was requested as the wrong type");
			return nullptr;
		}
		if (!view.asset) {
			warnOnce(handle, "asset '" + view.metadata.path.string() + "' is not loaded");
			return nullptr;
		}
		return view.asset;
	}

	Ref<Texture> AssetManager::getTexture(AssetHandle handle) {
		Ref<Asset> asset = getRaw(handle, AssetType::TEXTURE);

		// Textures never come back null: show the magenta checkerboard instead of crashing.
		if (!asset && m_instance) asset = getRaw(m_instance->m_missingTexture, AssetType::TEXTURE);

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

	// Shared by every loadX(): find the registered file, load it if it isn't loaded yet.
	AssetHandle AssetManager::loadProjectAsset(const path& p, AssetType type, const LoadFn& load) {

		AssetHandle handle = getHandle(p);
		if (!handle) {
			MK_ERROR("AssetManager", "'{}' is not a known project asset (is it inside the project folder?)", p.string());
			return {};
		}

		AssetView& view = m_assetViews[handle];
		if (view.metadata.type != type) {
			MK_ERROR("AssetManager", "'{}' is not the type of asset you tried to load it as", p.string());
			return {};
		}

		// Already loaded? Then there is nothing to do (before, calling this twice made a second copy).
		if (view.metadata.state == AssetState::LOADED) return handle;

		view.asset = load(view.metadata.path);
		if (!view.asset) {
			MK_ERROR("AssetManager", "failed to load '{}'", p.string());
			return {};
		}

		view.asset->m_handle = handle;
		view.metadata.state = AssetState::LOADED;
		return handle;
	}

	AssetHandle AssetManager::loadTexture(const path& p, const TextureLoadConfig& loadConfig, const TextureSettings& settings) {
		if (!m_instance) return {};

		// A texture decoded from memory (e.g. an image embedded in a .glb) has no file of its own,
		// so it is registered by NAME like a procedural asset. The name MUST be unique per image, e.g. "hero.glb#0", "hero.glb#1".
		if (loadConfig.type == TextureLoadType::MEMORY) {
			if (AssetHandle existing = getHandle(p)) return existing;
			return m_instance->addProcedural(p, AssetType::TEXTURE, Texture::Load(p, loadConfig, settings));
		}

		return m_instance->loadProjectAsset(p, AssetType::TEXTURE, [&](const path& file) {
			return Texture::Load(file, loadConfig, settings);
			});
	}

	AssetHandle AssetManager::loadShader(const path& p) {
		if (!m_instance) return {};
		return m_instance->loadProjectAsset(p, AssetType::SHADER, [](const path& file) {
			return Shader::Load(file);
			});
	}

	AssetHandle AssetManager::loadFont(const path& p, const FontLoadConfig& loadConfig) {
		if (!m_instance) return {};
		return m_instance->loadProjectAsset(p, AssetType::FONT, [&](const path& file) {
			return Font::Load(file, loadConfig);
			});
	}

	AssetHandle AssetManager::loadModel(const path& p, const ModelLoadConfig& loadConfig) {
		if (!m_instance) return {};
		return m_instance->loadProjectAsset(p, AssetType::MODEL, [&](const path& file) {
			return Model::Load(file, loadConfig);
			});
	}

	void AssetManager::unload(AssetHandle handle) {
		if (!m_instance) return;

		auto it = m_instance->m_assetViews.find(handle);
		if (it == m_instance->m_assetViews.end()) return;

		// Only project assets can be loaded again. Procedural assets only exist in memory, so dropping them would lose them forever.
		if (it->second.metadata.source != AssetSource::PROJECT) return;

		// NB: if somebody else still holds a Ref to the asset it stays alive until they let go.
		it->second.asset.reset();
		it->second.metadata.state = AssetState::UNLOADED;
	}


	// ============================================================================================
	//  PROCEDURAL ASSETS (created from code)
	// ============================================================================================

	// Shared by every makeX() and the MEMORY texture path: register a finished asset under a name.
	AssetHandle AssetManager::addProcedural(const path& name, AssetType type, Ref<Asset> asset) {
		if (!asset) return {};

		std::string key = makeKey(name);
		AssetHandle handle = { ProjectManager::allocateProceduralID() }; // { hashName(key) };
		ASSERT((m_assetViews.find(handle) == m_assetViews.end()), "asset ID collision for '" + key + "'");

		asset->m_handle = handle;

		AssetMetadata metadata = { AssetSource::PROCEDURAL, AssetState::LOADED, type, name.lexically_normal() };
		m_assetHandles[key] = handle;				// <- the old make*() functions forgot this line
		m_assetViews[handle] = { metadata, asset };

		return handle;
	}

	AssetHandle AssetManager::makeTexture(const path& name, const TextureCreateConfig& createConfig, const TextureSettings& settings) {
		if (!m_instance) return {};

		if (AssetHandle existing = getHandle(name)) {
			MK_INFO("AssetManager", "'{}' already exists, reusing it", name.string());
			return existing;
		}
		return m_instance->addProcedural(name, AssetType::TEXTURE, Texture::Create(createConfig, settings));
	}

	AssetHandle AssetManager::makeShader(const path& name, const ShaderCreateConfig& createConfig) {
		if (!m_instance) return {};

		if (AssetHandle existing = getHandle(name)) {
			MK_INFO("AssetManager", "'{}' already exists, reusing it", name.string());
			return existing;
		}
		return m_instance->addProcedural(name, AssetType::SHADER, Shader::Create(name.lexically_normal(), createConfig));
	}

	AssetHandle AssetManager::makeMaterial(const path& name, const MaterialCreateConfig& createConfig) {
		if (!m_instance) return {};

		if (AssetHandle existing = getHandle(name)) {
			MK_INFO("AssetManager", "'{}' already exists, reusing it", name.string());
			return existing;
		}
		return m_instance->addProcedural(name, AssetType::MATERIAL, Material::Create(createConfig));
	}

} // mk
