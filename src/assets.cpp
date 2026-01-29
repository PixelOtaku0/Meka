#include <assets.hpp>

namespace MK {

	// Initialize the global window instance.
	AssetManager* AssetManager::m_instance = nullptr;


	void AssetManager::Init() {
		if (m_instance == nullptr) {
			m_instance = new AssetManager();
		}
	}
	void AssetManager::Shutdown() {
		if (m_instance != nullptr) {

			// delete instance
			delete m_instance;
			m_instance = nullptr;
		}
	}

} // MK