#pragma once

#include "config.hpp"
#include "texture.hpp"


namespace MK {

	class AssetManager {
	public:
		static void Init();
		static void Shutdown();

		static Ref<Texture> loadTexture(str id, str imagePath);
		static Ref<Texture> makeTexture(str id, i32 width, i32 height, i32 nrChannels);
		static Ref<Texture> getTexture(str id);

	private:
		AssetManager() = default;
		static AssetManager* m_instance;

		// Textures map
		std::unordered_map<str, Ref<Texture>> m_textures;
	};

} // MK