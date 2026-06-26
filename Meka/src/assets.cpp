#include <assets.hpp>
#include <texture.hpp>
#include <shader.hpp>
#include <font.hpp>
#include <model.hpp>
#include <material.hpp>
#include <yaml.h>

namespace MK {


	// Initialize the global window instance.
	AssetManager* AssetManager::m_instance = nullptr;


	void AssetManager::Init() {
		if (m_instance == nullptr) {
			m_instance = new AssetManager();

			// create default assets.

			//==================== DEFAULT TEXTURE ====================
			TextureSettings  settings = {};
			settings.MAG_FILTER = TextureMagFilter::NEAREST;
			settings.MIN_FILTER = TextureMinFilter::NEAREST;

			TextureCreateConfig createConfig = {};
			createConfig.Width = 1;
			createConfig.Height = 1;
			createConfig.Channels = TextureFormat::RGBA;

			std::vector<u8> pixelData = { 0xff, 0xff, 0xff, 0xff };
			m_instance->m_defaultTexture = makeTexture("Engine/Texture0", createConfig, settings);
			getTexture(m_instance->m_defaultTexture)->SetPixelData(pixelData);


			//==================== DEFAULT MATERIAL ====================
			MaterialCreateConfig materialCreateConfig = {};
			materialCreateConfig.diffuse = getDefaultTexture();
			materialCreateConfig.specular = getDefaultTexture();
			m_instance->m_defaultMaterial = makeMaterial("Engine/Material0", materialCreateConfig);

			getMaterial(m_instance->m_defaultMaterial);
		}
	}
	void AssetManager::Scan(path projectPath) {
		if (m_instance == nullptr) return;

		m_instance->loadMetadata(projectPath);
	}
	void AssetManager::Shutdown() {
		if (m_instance != nullptr) {

			// delete instance
			delete m_instance;
			m_instance = nullptr;
		}
	}

	// maps loadable types to an asset type.
	static std::unordered_map<str, AssetMetadata::AssetType> extToType = {

		// texture types
		{ ".png", AssetMetadata::AssetType::TEXTURE },
		{ ".jpg", AssetMetadata::AssetType::TEXTURE },
		{ ".bmp", AssetMetadata::AssetType::TEXTURE },
		{ ".webp", AssetMetadata::AssetType::TEXTURE },

		// model types
		{ ".glb", AssetMetadata::AssetType::MODEL },
		{ ".gltf", AssetMetadata::AssetType::MODEL },
		{ ".obj", AssetMetadata::AssetType::MODEL },
		{ ".fbx", AssetMetadata::AssetType::MODEL },
		{ ".ply", AssetMetadata::AssetType::MODEL },

		// font types
		{ ".ttf", AssetMetadata::AssetType::FONT },

		// material types
		// { ".mat", AssetMetadata::AssetType::MATERIAL },

		// shader types
		// { ".mksa", AssetMetadata::AssetType::SHADER },
	};

	void AssetManager::loadMetadata(path p) {
		m_assert(std::filesystem::exists(p) && std::filesystem::is_directory(p), "please enter a valid project directory");

		std::queue<path> genMetadataQueue;
		std::queue<path> loadMetadataQueue;

		// go through every path in the project and pick out what is needed.
		for (auto& entry : std::filesystem::recursive_directory_iterator(p)) {

			// if this is not a file, just go past it.
			if (!entry.is_regular_file()) continue;

			// if the file isn't of a supported extension, just go past it.
			auto it = extToType.find(entry.path().extension().string());
			if (it == extToType.end()) continue;

			// add to the queue
			if (!std::filesystem::exists(entry.path().string() + ".meta")) genMetadataQueue.push(entry.path());
			else loadMetadataQueue.push(entry.path());
		}

		// load the avaialable metadata thingies
		while (!loadMetadataQueue.empty()) {
			path assetPath = loadMetadataQueue.front();
			path metadataPath = assetPath.string() + ".meta";
			loadMetadataQueue.pop();

			u64 id;
			AssetMetadata::AssetType type;

			// read ".meta" file
			YAML::Node metadata = YAML::LoadFile(metadataPath.string());
			if (metadata["id"]) id = metadata["id"].as<u64>();
			if (metadata["type"]) type = (AssetMetadata::AssetType)metadata["type"].as<u64>();

			// create asset metadata
			nextProjectId = std::max(nextProjectId, id + 1);
			AssetHandle handle = { id };
			m_assetHandles[assetPath] = handle;
			m_assetViews[handle].metadata = { AssetMetadata::AssetSource::PROJECT, AssetMetadata::AssetState::UNLOADED, type, assetPath };
		}

		// create the matadata thingies
		while (!genMetadataQueue.empty()) {
			path assetPath = genMetadataQueue.front();
			path metadataPath = assetPath.string() + ".meta";
			genMetadataQueue.pop();

			u64 id = nextProjectId++;
			AssetMetadata::AssetType type = extToType[assetPath.extension().string()];

			// create ".meta" file
			YAML::Emitter emitter;
			emitter << YAML::BeginMap;
			emitter << YAML::Key << "version" << YAML::Value << 1;
			emitter << YAML::Key << "id" << YAML::Value << id;
			emitter << YAML::Key << "type" << YAML::Value << (u64)type;
			emitter << YAML::EndMap;
			writeF(metadataPath.string(), emitter.c_str());

			// create asset metadata
			AssetHandle handle = { id };
			m_assetHandles[assetPath] = handle;
			m_assetViews[handle].metadata = { AssetMetadata::AssetSource::PROJECT, AssetMetadata::AssetState::UNLOADED, type, assetPath };
		}
	}


	// AssetHandle
	AssetHandle AssetManager::getHandle(path path) {
		if (m_instance != nullptr) {

			// attempt to find the handle in the handle map.
			auto it = m_instance->m_assetHandles.find(path.lexically_normal());
			if (it != m_instance->m_assetHandles.end())
				return it->second;
		}
		return {};
	}


	AssetHandle AssetManager::loadTexture(path path, const struct TextureLoadConfig& loadConfig, const struct TextureSettings& settings) {
		if (!m_instance) return {};

		if (loadConfig.type == TextureLoadType::MEMORY) {

			// check if the id is in use
			auto it = m_instance->m_assetHandles.find(path.lexically_normal());
			m_assert((it == m_instance->m_assetHandles.end()), "id already exists");	// TODO: do something about this.

			// create asset metadata
			AssetHandle handle = { m_instance->nextProceduralId++ };
			m_instance->m_assetHandles[path] = handle;
			m_instance->m_assetViews[handle].metadata = { AssetMetadata::AssetSource::PROCEDURAL, AssetMetadata::AssetState::LOADED, AssetMetadata::AssetType::TEXTURE, path };
		}

		// get the assetView
		auto it = m_instance->m_assetHandles.find(path.lexically_normal());
		m_assert((it != m_instance->m_assetHandles.end()), "invalid path!");

		// create and store the asset
		AssetHandle handle = it->second;
		m_instance->m_assetViews[handle].asset = Texture::Load(path.lexically_normal(), loadConfig, settings);
		return handle;

	}
	AssetHandle AssetManager::makeTexture(path path, const struct TextureCreateConfig& createConfig, const struct TextureSettings& settings) {
		if (!m_instance) return {};

		// check if the id is in use
		auto it = m_instance->m_assetHandles.find(path.lexically_normal());
		m_assert((it == m_instance->m_assetHandles.end()), "id already exists");

		// create stuff
		AssetHandle handle = { m_instance->nextProceduralId++ };
		AssetMetadata metadata = { AssetMetadata::AssetSource::PROCEDURAL, AssetMetadata::AssetState::LOADED, AssetMetadata::AssetType::TEXTURE, path.lexically_normal() };
		Ref<Asset> asset = Texture::Create(createConfig, settings);
		m_instance->m_assetViews[handle] = { metadata, asset };

		return handle;
	}
	Ref<class Texture> AssetManager::getTexture(AssetHandle handle) {
		if (!m_instance) return nullptr;

		auto it = m_instance->m_assetViews.find(handle);
		if (it == m_instance->m_assetViews.end()) return nullptr;

		m_assert((it->second.metadata.type == AssetMetadata::AssetType::TEXTURE), "attempting to retrieve asset of the incorrect type");
		return std::dynamic_pointer_cast<Texture>(it->second.asset);
	}

	// Shaders
	AssetHandle AssetManager::loadShader(path path, const struct ShaderLoadConfig& loadConfig) {
		if (!m_instance) return {};

		auto it = m_instance->m_assetHandles.find(path.lexically_normal());
		m_assert((it != m_instance->m_assetHandles.end()), "invalid path!");

		AssetHandle handle = it->second;
		m_instance->m_assetViews[handle].asset = Shader::Load(path);
		return handle;
	}
	AssetHandle AssetManager::makeShader(path path, const struct ShaderCreateConfig& createConfig) {
		if (!m_instance) return {};

		// check if the id is in use
		auto it = m_instance->m_assetHandles.find(path.lexically_normal());
		m_assert((it == m_instance->m_assetHandles.end()), "id already exists");

		// create stuff
		AssetHandle handle = { m_instance->nextProceduralId++ };
		AssetMetadata metadata = { AssetMetadata::AssetSource::PROCEDURAL, AssetMetadata::AssetState::LOADED, AssetMetadata::AssetType::SHADER, path.lexically_normal() };
		Ref<Asset> asset = Shader::Create(path.lexically_normal(), createConfig);
		m_instance->m_assetViews[handle] = { metadata, asset };

		return handle;
	}
	Ref<class Shader> AssetManager::getShader(AssetHandle handle) {
		if (!m_instance) return nullptr;

		auto it = m_instance->m_assetViews.find(handle);
		if (it == m_instance->m_assetViews.end()) return nullptr;

		m_assert((it->second.metadata.type == AssetMetadata::AssetType::SHADER), "attempting to retrieve asset of the incorrect type");
		return std::dynamic_pointer_cast<Shader>(it->second.asset);
	}

	// Font
	AssetHandle AssetManager::loadFont(path path, const struct FontLoadConfig& loadConfig) {
		if (!m_instance) return {};

		auto it = m_instance->m_assetHandles.find(path.lexically_normal());
		m_assert((it != m_instance->m_assetHandles.end()), "invalid path!");

		AssetHandle handle = it->second;
		m_instance->m_assetViews[handle].asset = Font::Load(path, loadConfig);
		return handle;
	}
	Ref<class Font> AssetManager::getFont(AssetHandle handle) {
		if (!m_instance) return nullptr;

		auto it = m_instance->m_assetViews.find(handle);
		if (it == m_instance->m_assetViews.end()) return nullptr;

		m_assert((it->second.metadata.type == AssetMetadata::AssetType::FONT), "attempting to retrieve asset of the incorrect type");
		return std::dynamic_pointer_cast<Font>(it->second.asset);
	}

	// Model
	AssetHandle AssetManager::loadModel(path path, const struct ModelLoadConfig& loadConfig) {
		if (!m_instance) return {};

		auto it = m_instance->m_assetHandles.find(path.lexically_normal());
		m_assert((it != m_instance->m_assetHandles.end()), "invalid path!");

		AssetHandle handle = it->second;
		m_instance->m_assetViews[handle].asset = Model::Load(path, loadConfig);
		return handle;
	}
	Ref<class Model> AssetManager::getModel(AssetHandle handle) {
		if (!m_instance) return nullptr;

		auto it = m_instance->m_assetViews.find(handle);
		if (it == m_instance->m_assetViews.end()) return nullptr;

		m_assert((it->second.metadata.type == AssetMetadata::AssetType::MODEL), "attempting to retrieve asset of the incorrect type");
		return std::dynamic_pointer_cast<Model>(it->second.asset);
	}

	// Material
	AssetHandle AssetManager::makeMaterial(path path, const struct MaterialCreateConfig& createConfig) {
		if (!m_instance) return {};

		// check if the id is in use
		auto it = m_instance->m_assetHandles.find(path.lexically_normal());
		m_assert((it == m_instance->m_assetHandles.end()), "id already exists");

		// create stuff
		AssetHandle handle = { m_instance->nextProceduralId++ };
		AssetMetadata metadata = { AssetMetadata::AssetSource::PROCEDURAL, AssetMetadata::AssetState::LOADED, AssetMetadata::AssetType::MATERIAL, path.lexically_normal() };
		Ref<Asset> asset = Material::Create(createConfig);
		m_instance->m_assetViews[handle] = { metadata, asset };

		return handle;
	}
	Ref<class Material> AssetManager::getMaterial(AssetHandle handle) {
		if (!m_instance) return nullptr;

		auto it = m_instance->m_assetViews.find(handle);
		if (it == m_instance->m_assetViews.end()) return nullptr;

		m_assert((it->second.metadata.type == AssetMetadata::AssetType::MATERIAL), "attempting to retrieve asset of the incorrect type");
		return std::dynamic_pointer_cast<Material>(it->second.asset);
	}

	// Default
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
	AssetHandle AssetManager::getDefaultMaterial() {
		if (m_instance) return m_instance->m_defaultMaterial;
		return {};
	}


} // MK