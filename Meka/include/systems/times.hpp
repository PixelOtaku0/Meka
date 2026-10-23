#pragma once

#include <core.hpp>

namespace mk {

#define PROFILE_CONCAT_IMPL(x, y) x##y
#define PROFILE_CONCAT(x, y) PROFILE_CONCAT_IMPL(x, y)
#define ProfileFunction() ::mk::Times::ScopeTimer PROFILE_CONCAT(__scopeTimer_, __LINE__)(__func__)
#define ProfileScope(name) ::mk::Times::ScopeTimer PROFILE_CONCAT(__scopeTimer_, __LINE__)(name)
    
    // ... TODO: make this better somehow
    struct TimeStep {
        f32 gameTime = 0.0f;
        f32 realTime = 0.0f;

        TimeStep() = default;
        TimeStep(f32 gameTime, f32 realTime) : gameTime(gameTime), realTime(realTime) {}
    };

    // ...
    class Times {
        friend class Application;
    public:

        // ...
        struct ScopeTimer {
            const char* name;
            f64 startTime;

            ScopeTimer(const char* name);
            ~ScopeTimer();
        };

        static const TimeStep getTimeStep();
        static f64 getTime();
        static f64 getDeltaTime();
        static f64 getUnclampedDeltaTime();
        static f64 getActiveTime();

        static void setTimeScale(u32 scale = 1.0f);
        static u32 getTimeScale();

        static const std::unordered_map<std::string_view, u64>* getProfileIDs();
        static f64 getProfile(u64 id);

        static void SwapBuffers();

    private:
        static void Init();
        static void Shutdown();
        static void Update();

        static u64 getOrCreateProfileID(std::string_view name);
    };

} // mk