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

			/*

			//==================== DEFAULT TEXTURE ====================
			TextureSettings  settings = {};
			settings.MAG_FILTER = TextureMagFilter::NEAREST;
			settings.MIN_FILTER = TextureMinFilter::NEAREST;

			TextureCreateConfig createConfig = {};
			createConfig.Width = 1;
			createConfig.Height = 1;
			createConfig.Channels = TextureFormat::RGBA;

			std::vector<u8> pixelData = { 0xff, 0xff, 0xff, 0xff };
			m_instance->m_defaultTexture = makeTexture("white", createConfig, settings);
			getTexture(m_instance->m_defaultTexture)->SetPixelData(pixelData);


			//==================== DEFAULT MATERIAL ====================
			MaterialCreateConfig materialCreateConfig = {};
			materialCreateConfig.diffuse = getDefaultTexture();
			materialCreateConfig.specular = getDefaultTexture();
			m_instance->m_defaultMaterial = makeMaterial("material0", materialCreateConfig);

			getMaterial(m_instance->m_defaultMaterial);

			*/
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

		// model types
		{ ".glb", AssetMetadata::AssetType::MODEL },
		{ ".gltf", AssetMetadata::AssetType::MODEL },
		{ ".obj", AssetMetadata::AssetType::MODEL },
		{ ".fbx", AssetMetadata::AssetType::MODEL },

		// font types
		{ ".ttf", AssetMetadata::AssetType::FONT },

		// material types
		// { ".mat", AssetMetadata::AssetType::MATERIAL },

		// shader types
		// { ".vert", AssetMetadata::AssetType::SHADER },
		// { ".frag", AssetMetadata::AssetType::SHADER },
		// { ".comp", AssetMetadata::AssetType::SHADER },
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
			nextId = std::max(nextId, id + 1);
			AssetHandle handle = { id };
			m_assetHandles[assetPath.string()] = handle;
			m_assetMetadata[handle] = { AssetMetadata::AssetSource::PROJECT, type, assetPath };
		}

		// create the matadata thingies
		while (!genMetadataQueue.empty()) {
			path assetPath = genMetadataQueue.front();
			path metadataPath = assetPath.string() + ".meta";
			genMetadataQueue.pop();

			u64 id = nextId++;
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
			m_assetHandles[assetPath.string()] = handle;
			m_assetMetadata[handle] = { AssetMetadata::AssetSource::PROJECT, type, assetPath };
		}
	}


	// AssetHandle
	AssetHandle AssetManager::getHandle(str id) {
		if (m_instance != nullptr) {

			// attempt to find the handle in the handle map.
			auto it = m_instance->m_assetHandles.find(id);
			if (it != m_instance->m_assetHandles.end())
				return it->second;
		}
		return {};
	}


	AssetHandle AssetManager::loadTexture(str id, const struct TextureLoadConfig& loadConfig, const struct TextureSettings& settings) {
		return {};
	}
	AssetHandle AssetManager::makeTexture(str id, const struct TextureCreateConfig& createConfig, const struct TextureSettings& settings) {
		return {};
	}
	Ref<class Texture> AssetManager::getTexture(AssetHandle handle) {
		return nullptr;
	}

	// Shaders
	AssetHandle AssetManager::loadShader(str id, const struct ShaderLoadConfig& loadConfig) {
		return {};
	}
	AssetHandle AssetManager::makeShader(str id, const struct ShaderCreateConfig& createConfig) {
		return {};
	}
	Ref<class Shader> AssetManager::getShader(AssetHandle handle) {
		return nullptr;
	}

	// Font
	AssetHandle AssetManager::loadFont(str id, const struct FontLoadConfig& loadConfig) {
		return {};
	}
	Ref<class Font> AssetManager::getFont(AssetHandle handle) {
		return nullptr;
	}

	// Model
	AssetHandle AssetManager::loadModel(str id, const struct ModelLoadConfig& loadConfig) {
		return {};
	}
	Ref<class Model> AssetManager::getModel(AssetHandle handle) {
		return nullptr;
	}

	// Material
	AssetHandle AssetManager::makeMaterial(str id, const struct MaterialCreateConfig& createConfig) {
		return {};
	}
	Ref<class Material> AssetManager::getMaterial(AssetHandle handle) {
		return nullptr;
	}

	// Default
	AssetHandle AssetManager::getDefaultTexture() {
		if (m_instance) return m_instance->m_defaultTexture;
		return {};
	}
	AssetHandle AssetManager::getDefaultMaterial() {
		if (m_instance) return m_instance->m_defaultMaterial;
		return {};
	}

	/*


	// Textures
	AssetHandle AssetManager::loadTexture(str id, const TextureLoadConfig& loadConfig, const TextureSettings& settings) {
		if (m_instance != nullptr) {

			// check if asset ID is in use.
			if (m_instance->assetHandles.find(id) != m_instance->assetHandles.end()) {
				std::cout << "\033[31mAttempting to create an asset with an ID that's already in use!\033[0m\n";
				return {};
			}

			// generate asset handle.
			AssetHandle handle = { nextHandle++ };
			m_instance->assetHandles[id] = handle;

			// capture asset metadata.
			AssetMetadata metadata = {};
			metadata.path = loadConfig.imagePath;
			metadata.type = AssetMetadata::AssetType::TEXTURE;
			metadata.createType = AssetMetadata::AssetCreateType::LOADED;

			// make a new texture.
			Ref<Texture> texture = Texture::Load(loadConfig, settings);

			// create asset view.
			m_instance->assetViews[handle] = { metadata, texture };

			// return handle
			return handle;

		}
		return {};
	}
	AssetHandle AssetManager::makeTexture(str id, const TextureCreateConfig& createConfig, const TextureSettings& settings) {
		if (m_instance != nullptr) {

			// check if asset ID is in use.
			if (m_instance->assetHandles.find(id) != m_instance->assetHandles.end()) {
				std::cout << "\033[31mAttempting to create an asset with an ID that's already in use!\033[0m\n";
				return {};
			}

			// generate asset handle.
			AssetHandle handle = { nextHandle++ };
			m_instance->assetHandles[id] = handle;

			// capture asset metadata.
			AssetMetadata metadata = {};
			metadata.type = AssetMetadata::AssetType::TEXTURE;
			metadata.createType = AssetMetadata::AssetCreateType::PROCEDURAL;

			// make a new texture.
			Ref<Texture> texture = Texture::Create(createConfig, settings);

			// create asset view.
			m_instance->assetViews[handle] = { metadata, texture };

			// return handle
			return handle;

		}
		return {};
	}
	Ref<Texture> AssetManager::getTexture(AssetHandle handle) {
		if (m_instance != nullptr) {
			auto it = m_instance->assetViews.find(handle);

			// return nullptr if the asset handle does not exist.
			if (it == m_instance->assetViews.end()) return nullptr;

			AssetView& view = it->second;

			// check if the asset is of the appropriate type.
			m_assert((view.metadata.type == AssetMetadata::AssetType::TEXTURE), "attempted to retrieve a texture with a handle that is assigned to an asset of a different type!");

			// return the appropriately casted asset.
			return std::dynamic_pointer_cast<Texture>(it->second.asset);
		}
		return nullptr;
	}


	// Shaders
	AssetHandle AssetManager::loadShader(str id, const ShaderLoadConfig& loadConfig) {
		if (m_instance != nullptr) {

			// check if asset ID is in use.
			if (m_instance->assetHandles.find(id) != m_instance->assetHandles.end()) {
				std::cout << "\033[31mAttempting to create an asset with an ID that's already in use!\033[0m\n";
				return {};
			}

			// generate asset handle.
			AssetHandle handle = { nextHandle++ };
			m_instance->assetHandles[id] = handle;

			// capture asset metadata.
			AssetMetadata metadata = {};
			metadata.path = "";
			metadata.type = AssetMetadata::AssetType::SHADER;
			metadata.createType = AssetMetadata::AssetCreateType::LOADED;

			// make a new shader.
			Ref<Shader> shader = Shader::Load(loadConfig);

			// create asset view.
			m_instance->assetViews[handle] = { metadata, shader };

			// return handle
			return handle;

		}
		return {};
	}
	AssetHandle AssetManager::makeShader(str id, const ShaderCreateConfig& createConfig) {
		if (m_instance != nullptr) {

			// check if asset ID is in use.
			if (m_instance->assetHandles.find(id) != m_instance->assetHandles.end()) {
				std::cout << "\033[31mAttempting to create an asset with an ID that's already in use!\033[0m\n";
				return {};
			}

			// generate asset handle.
			AssetHandle handle = { nextHandle++ };
			m_instance->assetHandles[id] = handle;

			// capture asset metadata.
			AssetMetadata metadata = {};
			metadata.type = AssetMetadata::AssetType::SHADER;
			metadata.createType = AssetMetadata::AssetCreateType::PROCEDURAL;

			// make a new shader.
			Ref<Shader> shader = Shader::Create(createConfig);

			// create asset view.
			m_instance->assetViews[handle] = { metadata, shader };

			// return handle
			return handle;

		}
		return {};
	}
	Ref<Shader> AssetManager::getShader(AssetHandle handle) {
		if (m_instance != nullptr) {
			auto it = m_instance->assetViews.find(handle);

			// return nullptr if the asset handle does not exist.
			if (it == m_instance->assetViews.end()) return nullptr;

			AssetView& view = it->second;

			// check if the asset is of the appropriate type.
			m_assert((view.metadata.type == AssetMetadata::AssetType::SHADER), "attempted to retrieve a shader with a handle that is assigned to an asset of a different type!");

			// return the appropriately casted asset.
			return std::dynamic_pointer_cast<Shader>(it->second.asset);
		}
		return nullptr;
	}


	// Fonts
	AssetHandle AssetManager::loadFont(str id, const FontLoadConfig& loadConfig) {
		if (m_instance != nullptr) {

			// check if asset ID is in use.
			if (m_instance->assetHandles.find(id) != m_instance->assetHandles.end()) {
				std::cout << "\033[31mAttempting to create an asset with an ID that's already in use!\033[0m\n";
				return {};
			}

			// generate asset handle.
			AssetHandle handle = { nextHandle++ };
			m_instance->assetHandles[id] = handle;

			// capture asset metadata.
			AssetMetadata metadata = {};
			metadata.path = loadConfig.fontPath;
			metadata.type = AssetMetadata::AssetType::FONT;
			metadata.createType = AssetMetadata::AssetCreateType::LOADED;

			// make a new texture.
			Ref<Font> font = Font::Load(id, loadConfig);

			// create asset view.
			m_instance->assetViews[handle] = { metadata, font };

			// return handle
			return handle;

		}
		return {};
	}
	Ref<Font> AssetManager::getFont(AssetHandle handle) {
		if (m_instance != nullptr) {
			auto it = m_instance->assetViews.find(handle);

			// return nullptr if the asset handle does not exist.
			if (it == m_instance->assetViews.end()) return nullptr;

			AssetView& view = it->second;

			// check if the asset is of the appropriate type.
			m_assert((view.metadata.type == AssetMetadata::AssetType::FONT), "attempted to retrieve a font with a handle that is assigned to an asset of a different type!");

			// return the appropriately casted asset.
			return std::dynamic_pointer_cast<Font>(it->second.asset);
		}
		return nullptr;
	}



	// Model
	AssetHandle AssetManager::loadModel(str id, const struct ModelLoadConfig& loadConfig) {
		if (m_instance != nullptr) {

			// check if asset ID is in use.
			if (m_instance->assetHandles.find(id) != m_instance->assetHandles.end()) {
				std::cout << "\033[31mAttempting to create an asset with an ID that's already in use!\033[0m\n";
				return {};
			}

			// generate asset handle.
			AssetHandle handle = { nextHandle++ };
			m_instance->assetHandles[id] = handle;

			// capture asset metadata.
			AssetMetadata metadata = {};
			metadata.path = loadConfig.modelPath;
			metadata.type = AssetMetadata::AssetType::MODEL;
			metadata.createType = AssetMetadata::AssetCreateType::LOADED;

			// make a new texture.
			Ref<Model> model = Model::Load(loadConfig);

			// create asset view.
			m_instance->assetViews[handle] = { metadata, model };

			// return handle
			return handle;

		}
		return {};
	}
	Ref<class Model> AssetManager::getModel(AssetHandle handle) {
		if (m_instance != nullptr) {
			auto it = m_instance->assetViews.find(handle);

			// return nullptr if the asset handle does not exist.
			if (it == m_instance->assetViews.end()) return nullptr;

			AssetView& view = it->second;

			// check if the asset is of the appropriate type.
			m_assert((view.metadata.type == AssetMetadata::AssetType::MODEL), "attempted to retrieve a font with a handle that is assigned to an asset of a different type!");

			// return the appropriately casted asset.
			return std::dynamic_pointer_cast<Model>(it->second.asset);
		}
		return nullptr;
	}


	AssetHandle AssetManager::makeMaterial(str id, const struct MaterialCreateConfig& createConfig) {
		if (m_instance != nullptr) {

			// check if asset ID is in use.
			if (m_instance->assetHandles.find(id) != m_instance->assetHandles.end()) {
				std::cout << "\033[31mAttempting to create an asset with an ID that's already in use!\033[0m\n";
				return {};
			}

			// generate asset handle.
			AssetHandle handle = { nextHandle++ };
			m_instance->assetHandles[id] = handle;

			// capture asset metadata.
			AssetMetadata metadata = {};
			metadata.type = AssetMetadata::AssetType::MATERIAL;
			metadata.createType = AssetMetadata::AssetCreateType::PROCEDURAL;

			// make a new shader.
			Ref<Material> material = Material::Create(createConfig);

			// create asset view.
			m_instance->assetViews[handle] = { metadata, material };

			// return handle
			return handle;

		}
		return {};
	}
	Ref<class Material> AssetManager::getMaterial(AssetHandle handle) {
		if (m_instance != nullptr) {
			auto it = m_instance->assetViews.find(handle);

			// return nullptr if the asset handle does not exist.
			if (it == m_instance->assetViews.end()) return nullptr;
			AssetView& view = it->second;

			// check if the asset is of the appropriate type.
			m_assert((view.metadata.type == AssetMetadata::AssetType::MATERIAL), "attempted to retrieve a material with a handle that is assigned to an asset of a different type!");
			return std::dynamic_pointer_cast<Material>(it->second.asset);
		}
		return nullptr;
	}

	*/

} // MK