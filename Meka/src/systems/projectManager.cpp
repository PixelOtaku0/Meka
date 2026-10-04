#include <systems/projectManager.hpp>

#include <utils.hpp>

#include <yaml-cpp/yaml.h>

namespace mk {

    ProjectManager* ProjectManager::m_instance = nullptr;
    
	void ProjectManager::Init(path p) {
		if (m_instance == nullptr) {
			m_instance = new ProjectManager();

            // Save the path to the project
            m_instance->projectPath = p.lexically_normal();

            // Read stuff from the project file (.meka)
			YAML::Node projectFile = YAML::LoadFile((p / ".meka").string());
			if (projectFile["nextEntityID"]) m_instance->nextEntityID = projectFile["nextEntityID"].as<u64>();
			if (projectFile["nextProjectID"]) m_instance->nextProjectID = projectFile["nextProjectID"].as<u64>();

            // Sync project file
            sync();
		}
	}
	void ProjectManager::Shutdown() {
		if (m_instance != nullptr) {

            // Write stuff to the project file
            sync();

			delete m_instance;
			m_instance = nullptr;
		}
	}

    path ProjectManager::getProjectPath() {
        if (m_instance == nullptr) return "C:/";
        return m_instance->projectPath;
    }

    void ProjectManager::sync() {
        if (m_instance == nullptr) return;

		// update .meka file
		YAML::Emitter emitter;
		emitter << YAML::BeginMap;
		emitter << YAML::Key << "nextEntityID" << YAML::Value << m_instance->nextEntityID;
		emitter << YAML::Key << "nextProjectID" << YAML::Value << m_instance->nextProjectID;
		emitter << YAML::EndMap;
		writeF((getProjectPath() / ".meka"), emitter.c_str());

    }
        
	u64 ProjectManager::allocateEntityID() {
        if (m_instance == nullptr) return 0;
		return m_instance->nextEntityID++;
	}
	u64 ProjectManager::allocateProjectID() {
        if (m_instance == nullptr) return 0;
		return m_instance->nextProjectID++;
	}
	u64 ProjectManager::allocateProceduralID() {
        if (m_instance == nullptr) return 0;
		return m_instance->nextProceduralID++;
	}

	void ProjectManager::reserveProjectID(u64 id) {
		if (m_instance == nullptr) return;
		if (id <= m_instance->nextProjectID) m_instance->nextProjectID = id + 1;
	}

} // mk