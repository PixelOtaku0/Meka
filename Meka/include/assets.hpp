#pragma once

#include "config.hpp"
#include "texture.hpp"
#include "shader.hpp"


namespace MK {

	class AssetManager {
	public:
		static void Init();
		static void Shutdown();

		// Textures
		static Ref<Texture> loadTexture(str id, str imagePath);
		static Ref<Texture> makeTexture(str id, i32 width, i32 height, i32 nrChannels);
		static Ref<Texture> getTexture(str id);

		// Textures
		//static Ref<Shader> loadShader(str id, str vertPath, str fragPath);
		static Ref<Shader> makeShader(str id, str vertSrc, str fragSrc);
		static Ref<Shader> getShader(str id);

	private:
		AssetManager() = default;
		static AssetManager* m_instance;

		// Textures map
		std::unordered_map<str, Ref<Texture>> m_textures;

		// Shader map
		std::unordered_map<str, Ref<Shader>> m_shaders;
	};

} // MK