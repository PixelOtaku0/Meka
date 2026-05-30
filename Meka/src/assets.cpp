#include <assets.hpp>
#include <texture.hpp>
#include <shader.hpp>
#include <font.hpp>
#include <model.hpp>
#include <material.hpp>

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
			m_instance->m_defaultTexture = makeTexture("white", createConfig, settings);
			getTexture(m_instance->m_defaultTexture)->SetPixelData(pixelData);


			//==================== DEFAULT MATERIAL ====================
			MaterialCreateConfig materialCreateConfig = {};
			materialCreateConfig.diffuse = getDefaultTexture();
			materialCreateConfig.specular = getDefaultTexture();
			m_instance->m_defaultMaterial = makeMaterial("material0", materialCreateConfig);

			getMaterial(m_instance->m_defaultMaterial);
		}
	}
	void AssetManager::Shutdown() {
		if (m_instance != nullptr) {

			// delete instance
			delete m_instance;
			m_instance = nullptr;
		}
	}


	// AssetHandle
	AssetHandle AssetManager::getHandle(str id) {
		if (m_instance != nullptr) {

			// attempt to find the handle in the handle map.
			auto it = m_instance->assetHandles.find(id);
			if (it != m_instance->assetHandles.end()) {
				return it->second;
			}
		}
		return {};
	}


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


	AssetHandle AssetManager::getDefaultTexture() {
		if (m_instance != nullptr) {
			return m_instance->m_defaultTexture;
		}
		return {};
	}
	AssetHandle AssetManager::getDefaultMaterial() {
		if (m_instance != nullptr) {
			return m_instance->m_defaultMaterial;
		}
		return {};
	}

} // MK