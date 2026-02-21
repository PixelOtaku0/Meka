#include <assets.hpp>

namespace MK {

	// Initialize the global window instance.
	AssetManager* AssetManager::m_instance = nullptr;


	void AssetManager::Init() {
		if (m_instance == nullptr) {
			m_instance = new AssetManager();
		}

		// Make the default white texture.
		auto wt = makeTexture("White", 1, 1, 1);
		u8 data = 0xff;
		MK::setTextureData(wt, &data);

	}
	void AssetManager::Shutdown() {
		if (m_instance != nullptr) {

			// delete all the textures
			for (auto& [k, v] : m_instance->m_textures) {
				freeTexture(v);
			}

			// delete shaders
			//  ...

			// delete the fonts
			for (auto& [k, v] : m_instance->m_fonts) {
				v->del();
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
		return nullptr;
	}


	// Fonts
	Ref<UI::Font> AssetManager::loadFont(str id, str fontPath, i32 fontSize) {
		if (m_instance != nullptr) {

			// create font object, load the font from disk then generate font atlas.
			Ref<UI::Font> font = MakeRef<UI::Font>();
			m_assert(font->load(fontPath, fontSize), "Failed to load the font: '" + fontPath + "'");

			// store font in the Fonts map.
			m_instance->m_fonts[id] = font;
			m_assert(m_instance->m_fonts.find(id) != m_instance->m_fonts.end(), "Failed to add font with id '" + id + "' from path '" + fontPath + "' to AssetManager!\n");

			// return
			return m_instance->m_fonts.at(id);
		}
		return nullptr;
	}
	Ref<UI::Font> AssetManager::getFont(str id) {
		if (m_instance != nullptr) {

			// return a pointer to the font if it exists
			if (m_instance->m_fonts.find(id) == m_instance->m_fonts.end()) return nullptr;
			return m_instance->m_fonts.at(id);
		}
		return nullptr;
	}

} // MK