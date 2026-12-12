#include <filesystem>
#include <fstream>
#include <limits>
#include <system_error>
#include <utility>

#include <systems/projectManager.hpp>
#include <utils.hpp>

#include <yaml-cpp/yaml.h>


namespace mk {

	// ========================================================================================================	//
	//                                               STATIC DATA                                                //
	// ======================================================================================================== //

	namespace {

        // constants
        constexpr u64 ENTITY_ID_BEGIN       = (1ULL << 0u);
        constexpr u64 ENTITY_ID_END         = (1ULL << 32U);    // exclusive

        constexpr u64 PROJECT_ID_BEGIN      = (1ULL << 32U);
        constexpr u64 PROJECT_ID_END        = (1ULL << 48U);    // exclusive

        constexpr u64 PROCEDURAL_ID_BEGIN   = (1ULL << 48U);
        constexpr u64 PROCEDURAL_ID_END     = (1ULL << 63U);    // inclusive

        constexpr u32 PROJECT_FILE_VERSION = 1;

		// The project manager's static state
        struct State {

            b8 initialized  = false;
            b8 hasProject   = false;

            u64 nextEntityID        = ENTITY_ID_BEGIN;
            u64 nextProjectID       = PROJECT_ID_BEGIN;
            u64 nextProceduralID    = PROCEDURAL_ID_BEGIN;

            path projectPath            = {};
            ProjectSettings settings    = {};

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
        
        // normalize a project path
        path normalizePath(const path& value) {
            return value.empty() ? path{} : value.lexically_normal();
        }

        // check if a given project path is a valid Meka project
        bool isValidProjectDirectory(const path& projectPath) {
            std::error_code ec;
            return !projectPath.empty() && std::filesystem::exists(projectPath, ec) && !ec && std::filesystem::is_directory(projectPath, ec) && !ec;
        }

        // retrieve a value from the Meka file using YAML-CPP
        template<typename T>
        bool readIfPresent(const YAML::Node& node, const char* key, T& output) {

            // get the YAML::Node
            const YAML::Node value = node[key];

            // if the value we're looking for is not defined or is NULL, don't update the output and leave it's default value
            if (!value.IsDefined() || value.IsNull()) return true;

            // if the value is defined try to retrieve it
            try {
                output = value.as<T>();
                return true;
            }
            catch (const YAML::Exception& e) {
                MK_WARN("Project", "Failed to read {} from the project file: {}", key, e.what());
                return false;
            }
        }


        // validate the settings related to the window
        bool validateSettings(const ProjectSettings& settings) {
            
            // Avoid zero-sized windows and unreasonable values from malformed files.
            constexpr u32 MAX_WINDOW_DIMENSION = 32768;

            return settings.window.width > 0
                && settings.window.height > 0
                && settings.window.width <= MAX_WINDOW_DIMENSION
                && settings.window.height <= MAX_WINDOW_DIMENSION
                && !settings.window.title.empty();
        }

        
        // validate the settings related to the entity ID counters
        bool validateCounters(const State& s) {
            return s.nextEntityID >= ENTITY_ID_BEGIN
                && s.nextEntityID <= ENTITY_ID_END
                && s.nextProjectID >= PROJECT_ID_BEGIN
                && s.nextProjectID <= PROJECT_ID_END
                && s.nextProceduralID >= PROCEDURAL_ID_BEGIN;
        }

        // load the entity ID counters from the project files
        bool loadCounters(const YAML::Node& root, State& s) {

            // Version 1 stores counters under "[project]"
            YAML::Node projectNode = root["project"];

            if (!projectNode || !projectNode.IsMap()) {
                projectNode = root;
            }
            
            // read the individual values
            if (!readIfPresent(projectNode, "nextEntityID", s.nextEntityID))
                return false;
            if (!readIfPresent(projectNode, "nextProjectID", s.nextProjectID))
                return false;
            if (!readIfPresent(projectNode, "nextProceduralID", s.nextProceduralID))
                return false;

            // check if the loaded entity ID counters make sense
            return validateCounters(s);
        }


        // load the window related settings from the project file
        bool loadSettings(const YAML::Node& root, State& s) {

            // Version 1 stores counters under "[settings][window]"
            const YAML::Node settingsNode = root["settings"];
            if (!settingsNode) return true;
            if (!settingsNode.IsMap()) return false;

            const YAML::Node windowNode = settingsNode["window"];
            if (!windowNode) return true;
            if (!windowNode.IsMap()) return false;
            
            // read the individual values
            auto& window = s.settings.window;

            if (!readIfPresent(windowNode, "width", window.width))
                return false;
            if (!readIfPresent(windowNode, "height", window.height))
                return false;
            if (!readIfPresent(windowNode, "title", window.title))
                return false;
            if (!readIfPresent(windowNode, "maximized", window.maximized))
                return false;
            if (!readIfPresent(windowNode, "vsync", window.vsync))
                return false;

            // check if the window settings make sense
            return validateSettings(s.settings);
        }


        // read a project file
        bool readProjectFile(const path& projectPath, State& s) {

            // validate the project's directory
            if (!isValidProjectDirectory(projectPath)) return false;

            // validate the project's path
            const path filePath = projectPath / ".meka";
            std::error_code ec;
            if (!std::filesystem::is_regular_file(filePath, ec) || ec) return false;

            // attempt to load contents from the project file
            try {

                // read the project file and generate a YAML Node Tree
                const YAML::Node root = YAML::LoadFile(filePath.string());
                if (!root.IsMap()) return false;

                // get the version
                u32 version = 0;
                if (!readIfPresent(root, "version", version))   return false;
                if (version > PROJECT_FILE_VERSION)             return false;

                // set the default values for the entity ID counters and the other project settings
                s.nextEntityID = ENTITY_ID_BEGIN;
                s.nextProjectID = PROJECT_ID_BEGIN;
                s.nextProceduralID = PROCEDURAL_ID_BEGIN;
                s.settings = ProjectSettings{};

                // attempt to retrieve entity ID counters
                if (!loadCounters(root, s)) return false;

                // attempt to retrieve the other project settings
                if (!loadSettings(root, s)) return false;

                // set some other state
                s.projectPath = normalizePath(projectPath);
                s.hasProject = true;

                // return result
                return true;
            }
            catch (const YAML::Exception& e) {
                MK_ERROR("Project Manager", "Got a YAML-CPP error while reading from '{}': {}", projectPath.string(), e.what());
                return false;
            }
            catch (const std::filesystem::filesystem_error& e) {
                MK_ERROR("Project Manager", "Got a filesystem error while reading from '{}': {}", projectPath.string(), e.what());
                return false;
            }
        }

        // write a/to a project file
        bool writeProjectFile(const State& s) {

            // return if the ProjectManager was not initialized, or if the application wasn't initialized with a project
            if (!s.initialized || !s.hasProject) return false;

            // check if the project settings make sense, if not don't write them to a file
            if (!validateSettings(s.settings) || !validateCounters(s)) return false;

            // get the project file's path
            const path filePath = s.projectPath / ".meka";
            const path temporaryPath = s.projectPath / ".meka.tmp";

            // using YAML-CPP, write out the structure and contents of the project file
            YAML::Emitter emitter;
            emitter << YAML::BeginMap;

                emitter << YAML::Key << "version" << YAML::Value << PROJECT_FILE_VERSION;

                emitter << YAML::Key << "project" << YAML::Value;
                emitter << YAML::BeginMap;
                    emitter << YAML::Key << "nextEntityID" << YAML::Value << s.nextEntityID;
                    emitter << YAML::Key << "nextProjectID" << YAML::Value << s.nextProjectID;
                    emitter << YAML::Key << "nextProceduralID" << YAML::Value << s.nextProceduralID;
                emitter << YAML::EndMap;

                emitter << YAML::Key << "settings" << YAML::Value;
                emitter << YAML::BeginMap;
                    emitter << YAML::Key << "window" << YAML::Value;
                    emitter << YAML::BeginMap;
                        emitter << YAML::Key << "width" << YAML::Value << s.settings.window.width;
                        emitter << YAML::Key << "height" << YAML::Value << s.settings.window.height;
                        emitter << YAML::Key << "title" << YAML::Value << s.settings.window.title;
                        emitter << YAML::Key << "maximized" << YAML::Value << static_cast<bool>(s.settings.window.maximized);
                        emitter << YAML::Key << "vsync" << YAML::Value << static_cast<bool>(s.settings.window.vsync);
                    emitter << YAML::EndMap;
                emitter << YAML::EndMap;

            emitter << YAML::EndMap;

            // return if YAML-CPP failed
            if (!emitter.good()) return false;

            // Write to a temporary file first so a failed write is less likely to
            // leave the existing project file truncated.
            {
                std::ofstream file(temporaryPath, std::ios::out | std::ios::trunc);
                if (!file.is_open()) return false;

                file << emitter.c_str();
                file.flush();

                if (!file.good()) {
                    file.close();
                    std::error_code removeError;
                    std::filesystem::remove(temporaryPath, removeError);
                    return false;
                }
            }

            std::error_code ec;
            std::filesystem::rename(temporaryPath, filePath, ec);

            if (ec) {
                // Windows generally refuses to rename over an existing file.
                // Remove-and-rename is a fallback; the temporary file remains
                // available if the replacement still fails.
                std::error_code removeError;
                std::filesystem::remove(filePath, removeError);
                ec.clear();
                std::filesystem::rename(temporaryPath, filePath, ec);
            }

            if (ec) {
                std::error_code removeError;
                std::filesystem::remove(temporaryPath, removeError);
                return false;
            }

            return true;
        }


        // make sure that the allocated entity ID falls within the correct range
        u64 allocateFromRange(u64& nextID, u64 begin, u64 endExclusive) {
            if (nextID < begin || nextID >= endExclusive) return 0;
            return nextID++;
        }
        u64 allocateProceduralIDInternal(u64& nextID) {
            if (nextID < PROCEDURAL_ID_BEGIN || nextID == 0) return 0;

            const u64 allocated = nextID;

            if (nextID == std::numeric_limits<u64>::max()) {
                nextID = 0; // Zero is the exhausted sentinel.
            } else {
                ++nextID;
            }

            return allocated;
        }
	}

	// ========================================================================================================	//
	//                                            PROJECT MANAGER STUFF                                         //
	// ======================================================================================================== //

    bool ProjectManager::Init(const path& projectPath) {
        State& s = state();

        if (s.initialized) {
            if (projectPath.empty())
                return !s.hasProject;

            return s.hasProject && (normalizePath(projectPath) == s.projectPath);
        }

        s = State{};
        s.initialized = true;

        if (projectPath.empty())
            return true;

        if (LoadProjectFile(projectPath))
            return true;

        // Keep a valid no-project state if loading fails. This lets the caller
        // decide whether to abort startup or continue in standalone mode.
        s.projectPath.clear();
        s.hasProject = false;
        s.settings = ProjectSettings{};
        s.nextEntityID = ENTITY_ID_BEGIN;
        s.nextProjectID = PROJECT_ID_BEGIN;
        s.nextProceduralID = PROCEDURAL_ID_BEGIN;
        return false;
    }

    bool ProjectManager::LoadProjectFile(const path& projectPath) {
        State& s = state();

        if (!s.initialized || projectPath.empty())
            return false;

        State candidate = s;
        if (!readProjectFile(projectPath, candidate))
            return false;

        // Commit only after the complete file has been parsed and validated.
        candidate.initialized = true;
        s = std::move(candidate);
        return true;
    }

    bool ProjectManager::CreateProjectFile(const path& projectPath, const ProjectSettings& settings) {
        State& s = state();

        if (!s.initialized || projectPath.empty() || !validateSettings(settings)) return false;

        std::error_code ec;
        std::filesystem::create_directories(projectPath, ec);
        if (ec || !isValidProjectDirectory(projectPath))
            return false;

        // Creating a project must not silently overwrite an existing project.
        if (std::filesystem::exists(projectPath / ".meka", ec) || ec)
            return false;

        State candidate = {};
        candidate.initialized = true;
        candidate.hasProject = true;
        candidate.projectPath = normalizePath(projectPath);
        candidate.settings = settings;

        //
        if (!writeProjectFile(candidate)) return false;

        s = std::move(candidate);
        return true;
    }

    bool ProjectManager::sync() {
        return writeProjectFile(state());
    }

    bool ProjectManager::hasProject() {
        return state().initialized && state().hasProject;
    }

    bool ProjectManager::isInitialized() {
        return state().initialized;
    }

    ProjectSettings& ProjectManager::getSettings() {
        return state().settings;
    }

    const ProjectSettings& ProjectManager::getSettingsConst() {
        return state().settings;
    }

    u64 ProjectManager::allocateEntityID() {
        State& s = state();
        return (!s.initialized) ? 0u : allocateFromRange(s.nextEntityID, ENTITY_ID_BEGIN, ENTITY_ID_END);
    }

    u64 ProjectManager::allocateProjectID() {
        State& s = state();
        return (!s.initialized || !s.hasProject) ? 0u : allocateFromRange(s.nextProjectID, PROJECT_ID_BEGIN, PROJECT_ID_END);
    }

    u64 ProjectManager::allocateProceduralID() {
        State& s = state();
        return (!s.initialized) ? 0u : allocateProceduralIDInternal(s.nextProceduralID);
    }

    void ProjectManager::reserveProjectID(u64 id) {
        State& s = state();

        // early return if a project wasn't opened or if the ProjectManager wasn't initialized
        if (!s.initialized || !s.hasProject) return;

        // early return if the id is out of range
        if (id < PROJECT_ID_BEGIN || id >= PROJECT_ID_END) return;

        // Only move the counter forward. Never move it backwards when an older
        // asset is encountered after a newer one.
        if (id >= s.nextProjectID) s.nextProjectID = id + 1;
    }

    path ProjectManager::getProjectPath() {
        const State& s = state();
        return s.hasProject ? s.projectPath : path{};
    }

    void ProjectManager::Shutdown() {
        State& s = state();

        // early return if the ProjectManager wasn't initialized in the first place
        if (!s.initialized) return;

        // if a project exists, sync the changes
        if (s.hasProject) sync();

        // reset the state
        s = State{};
    }

}
