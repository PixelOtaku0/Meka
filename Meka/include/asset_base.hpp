#pragma once

#include <core.hpp>

namespace mk {

	class AssetManager;

	// A non-owning, disposable reference to an Asset in the `Project`
	struct AssetHandle {
		u64 id = 0;

		explicit operator bool() const {
			return (id == 0) ? false : true;
		}
		explicit operator u64() const {
			return id;
		}

		bool operator==(const AssetHandle& other) const {
			return (id == other.id);
		}
		bool operator!=(const AssetHandle& other) const {
			return (id != other.id);
		}
	};


	// Information related to an Asset. May be used when reloading assets.
	struct AssetMetadata {

		enum class AssetSource : u8 {
			PROCEDURAL,		// created within the engine but can appear in the content browser.
			PROJECT,		// to be view within the content browser.
			ENGINE,			// built-in.
		};

		enum class AssetState : u8 {
			LOADED,
			UNLOADED,
		};

		enum class AssetType : u8 {
			OTHER,
			TEXTURE,
			SHADER,
			FONT,
			MODEL,
			MATERIAL,
		};

		// The asset's path. Uses a default empty string for procedurally generated assets.
		AssetSource source = AssetSource::ENGINE;
		AssetState state = AssetState::UNLOADED;
		AssetType type = AssetType::OTHER;
		path path = "";
	};


	// The base class for all assets in the engine.
	class Asset : public std::enable_shared_from_this<Asset> {
		friend class AssetManager;
	public:
		virtual ~Asset() = default;

		// return the handle to be used to reference this Asset
		AssetHandle getHandle() { return m_handle; };

	private:
		AssetHandle m_handle = {};
	};

	// A bundle of the assets metadata and a reference to said asset
	struct AssetView {
		AssetMetadata metadata = {};
		Ref<Asset> asset = nullptr;
	};

} // mk