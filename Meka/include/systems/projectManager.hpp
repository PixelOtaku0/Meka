#pragma once

#include <core.hpp>

namespace mk {

    class Application;

    /*
    Settings that describe how an application should start when using a project.
    These are also usable without a project: ProjectManager keeps default settings
    in memory when no .meka file is loaded.
    */
    struct ProjectSettings {

        // The settings related to the window
        struct WindowSettings {
            b8 maximized    = false;
            b8 vsync        = true;
            u32 width       = 1280;
            u32 height      = 720;
            str title       = "Meka Editor";

        } window;

        ProjectSettings() = default;
    };


    class ProjectManager {
        friend class Application;

    public:
        // Creates the manager's in-memory state. An empty path means that Meka is
        // running without a project. A non-empty path attempts to load <path>/.meka.
        // Returns false if a project path was supplied but could not be loaded.
        static bool Init(const path& projectPath = {});

        // Loads an existing project file from a project directory.
        // The directory must contain a regular ".meka" file.
        static bool LoadProjectFile(const path& projectPath);

        // Creates a new .meka file in projectPath and makes that project active.
        // The directory is created if it does not already exist.
        static bool CreateProjectFile(const path& projectPath, const ProjectSettings& settings = {});

        // Writes the active project's settings and ID counters to disk.
        // Returns false when no project is active or writing fails.
        static bool sync();

        static bool hasProject();
        static bool isInitialized();

        // Mutable settings are intentionally exposed for the application/editor to
        // configure. Call sync() after changing settings if a project is active.
        static ProjectSettings& getSettings();
        static const ProjectSettings& getSettingsConst();

        static u64 allocateEntityID();
        static u64 allocateProjectID();
        static u64 allocateProceduralID();

        // Ensures that a previously encountered project asset ID will not be
        // allocated again. IDs outside the project-asset range are ignored.
        static void reserveProjectID(u64 id);

        // Returns an empty path when no project is active.
        static path getProjectPath();

    private:
        static void Shutdown();
    };

}
