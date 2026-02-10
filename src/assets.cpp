#include <assets.hpp>

namespace MK {

	// Initialize the global window instance.
	AssetManager* AssetManager::m_instance = nullptr;


	void AssetManager::Init() {
		if (m_instance == nullptr) {
			m_instance = new AssetManager();
		}
	}
	void AssetManager::Shutdown() {
		if (m_instance != nullptr) {

			// delete all the textures
			for (auto& [k, v] : m_instance->m_textures) {
				freeTexture(v);
			}

			// delete instance
			delete m_instance;
			m_instance = nullptr;
		}
	}


	// Textures
	Ref<Texture> AssetManager::loadTexture(str id, str imagePath) {
		if (m_instance != nullptr) {
			m_instance->m_textures[id] = createTexture(imagePath.c_str());

			// checks
			m_assert(m_instance->m_textures.find(id) != m_instance->m_textures.end(), "Failed to add texture with id '" + id + "' from path '" + imagePath + "' to AssetManager!\n");

			// return the texture
			return m_instance->m_textures.at(id);
		}
		return nullptr;
	}
	Ref<Texture> AssetManager::makeTexture(str id, i32 width, i32 height, i32 nrChannels) {
		if (m_instance != nullptr) {
			m_instance->m_textures[id] = createTexture(width, height, nrChannels);

			// checks
			m_assert(m_instance->m_textures.find(id) != m_instance->m_textures.end(), "Failed to make texture with id '" + id + " and add to AssetManager!\n");

			// return the texture
			return m_instance->m_textures.at(id);
		}

#ifdef __DEBUG__
		m_assert(0, "The texture '" + id + "' is not in the AssetManager!\n");
#endif
		return nullptr;
	}
	Ref<Texture> AssetManager::getTexture(str id) {
		if (m_instance != nullptr) {

			// return texture, if not found return nullptr.
			if (m_instance->m_textures.find(id) == m_instance->m_textures.end()) return nullptr;
			return m_instance->m_textures.at(id);
		}
		return nullptr;
	}

	// Shaders
	Ref<Shader> AssetManager::makeShader(str id, str vertSrc, str fragSrc) {
		if (m_instance != nullptr) {

			// make the shader.
			Ref<Shader> shader = MakeRef<Shader>();
			shader->create_from_src(vertSrc.c_str(), fragSrc.c_str());
			m_instance->m_shaders[id] = shader;

			// checks
			m_assert(m_instance->m_shaders.find(id) != m_instance->m_shaders.end(), "Failed to make shader with id '" + id + " and add to AssetManager!\n");

			// return the texture
			return m_instance->m_shaders.at(id);
		}
		return nullptr;
	}
	Ref<Shader> AssetManager::getShader(str id) {
		if (m_instance != nullptr) {

			// return texture, if not found return nullptr.
			if (m_instance->m_shaders.find(id) == m_instance->m_shaders.end()) return nullptr;
			return m_instance->m_shaders.at(id);
		}

#ifdef __DEBUG__
		m_assert(0, "The shader '" + id + "' is not in the AssetManager!\n");
#endif
		return nullptr;
	}

} // MK