#pragma once

#include <core.hpp>

namespace mk {

    // An interface into the `.meka` file of the project
    class ProjectManager {
    public:

        static void Init(path p);
        static void Shutdown();

        static path getProjectPath();

        static void sync();
        
		static u64 allocateEntityID();
		static u64 allocateProjectID();
		static u64 allocateProceduralID();

        static void reserveProjectID(u64 id);

    private:
        ProjectManager() = default;
        static ProjectManager* m_instance;

        u64 nextEntityID        = (1ULL << 00U);        // current available entity ID project-wide out of 4294967295
		u64 nextProjectID       = (1ULL << 32U);		// current available project ID project-wide out of 65536
		u64 nextProceduralID    = (1ULL << 48U);	    // current available procedural ID project-wide out of 65536

        path projectPath        = "C:/";                // the path to the project
    };

} // mk