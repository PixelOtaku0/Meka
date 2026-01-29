#pragma once

#include "config.hpp"

namespace MK {

	class AssetManager {
	public:
		static void Init();
		static void Shutdown();

	private:
		AssetManager() = default;
		static AssetManager* m_instance;
	};

} // MK