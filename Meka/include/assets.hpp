#pragma once

#include "config.hpp"
#include "texture.hpp"
#include "shader.hpp"
#include "ui/ui_font.hpp"


namespace MK {

	// A disopable object used to reference an Asset in the AssetManager.
	struct AssetHandle {
		u32 id = 0;
		u32 gen = 0;
	};

	struct AssetMetadata {

	};

	class AssetManager {
	public:
		static void Init();
		static void Shutdown();

		// Textures
		static Ref<Texture> loadTexture(str id, str imagePath);
		static Ref<Texture> makeTexture(str id, i32 width, i32 height, i32 nrChannels);
		static Ref<Texture> getTexture(str id);

		// Textures
		static Ref<Shader> makeShader(str id, str vertSrc, str fragSrc);
		static Ref<Shader> getShader(str id);

		// Font
		static Ref<UI::Font> loadFont(str id, str fontPath, i32 fontSize);
		static Ref<UI::Font> getFont(str id);

	private:
		AssetManager() = default;
		static AssetManager* m_instance;

		std::unordered_map<str, Ref<Texture>> m_textures;		// Textures map
		std::unordered_map<str, Ref<Shader>> m_shaders;			// Shader map
		std::unordered_map<str, Ref<UI::Font>> m_fonts;			// Fonts map
	};

} // MK