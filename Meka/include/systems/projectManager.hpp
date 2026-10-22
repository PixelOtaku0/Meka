#pragma once

#include <core.hpp>

namespace mk {

    // forward declaration
    class Application;


    // project settings
    struct ProjectSettings {

    };


    // An interface into the `.meka` file of the project
    class ProjectManager {
        friend class Application;
    public:

        static void sync();                     // saves changes to the ".meka" file in the project
        
		static u64 allocateEntityID();          // returns the next available entity ID
		static u64 allocateProjectID();         // returns the next available project asset ID
		static u64 allocateProceduralID();      // returns the next available procedural asset ID
        static void reserveProjectID(u64 id);   // moves the next available project asset ID past the given ID, so that the given ID cannot be allocated to a different asset

        static path getProjectPath();           // returns the path to the current opened project

    private:
        static void Init(path p);               // Initialize the project manager
        static void Shutdown();                 // Shutdown project manager

    };

} // mk