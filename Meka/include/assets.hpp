#pragma once

#include "config.hpp"
#include "texture.hpp"
#include "shader.hpp"
#include "ui/ui_font.hpp"


namespace MK {

	// A disopable object used to reference an Asset in the AssetManager.
	struct AssetHandle {
		u64 id = 0;

		// equality check.
		bool operator==(const AssetHandle& other) const {
			return (id == other.id);
		}
	};

	// Asset Handle Hash function
	struct AssetHandleHash {
		std::size_t operator()(const AssetHandle& handle) const {
			return handle.id;
		}
	};

	// Information related to an Asset. May be used when reloading assets.
	struct AssetMetadata {

		// The asset's type. The asset could either be loaded from disk or generated proceedurally.
		enum class AssetType {
			LOADED,
			PROCEDURAL,
		} type;

		// The asset's path. Uses a default empty string for procedurally generated assets.
		str path = "";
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
		Ref<Asset> asset;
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

		std::unordered_map<AssetHandle, AssetView, AssetHandleHash> assetViews;			// Views into assets.
		std::unordered_map<str, AssetHandle> assetHandles;								// Custom identifiers to Handles

		std::unordered_map<str, Ref<Texture>> m_textures;								// Textures map
		std::unordered_map<str, Ref<Shader>> m_shaders;									// Shader map
		std::unordered_map<str, Ref<UI::Font>> m_fonts;									// Fonts map
	};

} // MK