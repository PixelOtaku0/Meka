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

	// Information related to an Asset. May be used when reloading assets.
	struct AssetMetadata {
		enum class AssetType {
			LOADED,
			PROCEDURAL,
		};
	};

	// The base class for all assets in the engine.
	class Asset : public std::enable_shared_from_this<Asset> {
	public:
		virtual ~Asset() = default;

		// return the handle to be used to reference this Asset
		const AssetHandle getHandle() const;

	private:
		AssetHandle m_handle = {};
	};

	// A view into an Asset.
	struct AssetView {
		AssetMetadata metadata;
		WeakRef<Asset> weakRef;
	};



	// The Global Asset manager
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