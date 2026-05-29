#pragma once

#include "config.hpp"

namespace MK {

	static u64 nextHandle = 1;

	// A disopable object used to reference an Asset in the AssetManager.
	struct AssetHandle {
		u64 id = 0;

		// bool operator
		explicit operator bool() const {
			return (id == 0) ? false : true;
		}

		// equality check.
		bool operator==(const AssetHandle& other) const {
			return (id == other.id);
		}
	};

	// Information related to an Asset. May be used when reloading assets.
	struct AssetMetadata {

		// The asset's type. The asset could either be loaded from disk or generated proceedurally.
		enum class AssetCreateType : u8 {
			LOADED,
			PROCEDURAL,
		} createType;

		enum class AssetType : u8 {
			NONE,
			TEXTURE,
			SHADER,
			FONT,
			MODEL,
			MATERIAL,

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

} // MK