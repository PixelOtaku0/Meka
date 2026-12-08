#pragma once

#include <core.hpp>

namespace mk {

	// forward declarations
	class AssetManager;

	// A non-owning, disposable reference to an `Asset`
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
			PROCEDURAL,		// created procedurally by and used by the user during runtime.
			PROJECT,		// the assets in the project folder which one can view in the content browser.
			ENGINE,			// created procedurally by and used by the engine during runtime.
		};

		enum class AssetState : u8 {
			LOADED,			// asset has been loaded from memory and it's data is being referenced by the corresponding `AssetView`
			UNLOADED,		// asset has not been loaded from memory, call the corresponding 'loadX' (where X is an asset type) function to load it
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


	// The base class for anything that can be managed by the `AssetManager`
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