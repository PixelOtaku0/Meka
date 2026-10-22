#include <systems/projectManager.hpp>

#include <utils.hpp>

#include <yaml-cpp/yaml.h>

namespace mk {

	// ========================================================================================================	//
	//                                               STATIC DATA                                                //
	// ======================================================================================================== //

	namespace {

		// The project manager's static state
		struct State {

			b8 initialized = false;					// has the application been initialized???
			path projectPath = "C:/";				// the path to the project

			u64 nextEntityID = (1ULL << 00U);		// current available entity ID project-wide out of 4294967295
			u64 nextProjectID = (1ULL << 32U);		// current available project ID project-wide out of 65536
			u64 nextProceduralID = (1ULL << 48U);	// current available procedural ID project-wide out of 65536

		};

		// Returns the project manager's static state
		State& state() {
			static State s;
			return s;
		}

		// Is the project manager initialized???
		bool initialized() {
			return state().initialized;
		}
	}

	// ========================================================================================================	//
	//                                              APPLICATION STUFF                                           //
	// ======================================================================================================== //


	void ProjectManager::Init(path p) {
		if (initialized()) return;
		auto& s = state();
		s.initialized = true;

		// Save the path to the project
		s.projectPath = p.lexically_normal();

		// Read stuff from the project file (.meka)
		YAML::Node projectFile = YAML::LoadFile((p / ".meka").string());
		if (projectFile["nextEntityID"]) s.nextEntityID = projectFile["nextEntityID"].as<u64>();
		if (projectFile["nextProjectID"]) s.nextProjectID = projectFile["nextProjectID"].as<u64>();

		// Sync project file
		sync();
	}
	void ProjectManager::Shutdown() {
		if (!initialized()) return;
		auto& s = state();

		// Write stuff to the project file
		sync();
	}

	path ProjectManager::getProjectPath() {
		if (!initialized()) return "C:/";
		auto& s = state();
		return s.projectPath;
	}

	void ProjectManager::sync() {
		if (!initialized()) return;
		auto& s = state();

		// update .meka file
		YAML::Emitter emitter;
		emitter << YAML::BeginMap;
		emitter << YAML::Key << "nextEntityID" << YAML::Value << s.nextEntityID;
		emitter << YAML::Key << "nextProjectID" << YAML::Value << s.nextProjectID;
		emitter << YAML::EndMap;
		writeF((getProjectPath() / ".meka"), emitter.c_str());

	}

	u64 ProjectManager::allocateEntityID() {
		if (!initialized()) return 0;
		auto& s = state();
		return s.nextEntityID++;
	}
	u64 ProjectManager::allocateProjectID() {
		if (!initialized()) return 0;
		auto& s = state();
		return s.nextProjectID++;
	}
	u64 ProjectManager::allocateProceduralID() {
		if (!initialized()) return 0;
		auto& s = state();
		return s.nextProceduralID++;
	}

	void ProjectManager::reserveProjectID(u64 id) {
		if (!initialized()) return;
		auto& s = state();
		if (id <= s.nextProjectID) s.nextProjectID = id + 1;
	}

} // mk