#pragma once

#include <core.hpp>

#define PROFILE_CONCAT_IMPL(x, y) x##y
#define PROFILE_CONCAT(x, y) PROFILE_CONCAT_IMPL(x, y)

#define ProfileFunction() ::mk::Times::ScopeTimer PROFILE_CONCAT(__scopeTimer_, __LINE__)(__func__)
#define ProfileScope(name) ::mk::Times::ScopeTimer PROFILE_CONCAT(__scopeTimer_, __LINE__)(name)

namespace mk {

    constexpr u64 PROFILE_HISTORY_SIZE = 8;
    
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

        static const std::unordered_map<std::string_view, u64>* getProfileIDs();
        static f64 getProfile(u64 id);
        static void SwapBuffers();

    private:
        static void Init();
        static void Shutdown();
        static void Update();

        u64 getOrCreateProfileID(std::string_view name);

    private:
        static Times* m_instance;

        f64 m_totalTime = 0.0;
        f64 m_lastFrameTime = 0.0;
        f64 m_deltaTimeUnclamped = 0.0;
        f64 m_deltaTime = 0.0;
        u64 m_frameCnt = 0;

        u8 m_readIndex = 0;
        u8 m_writeIndex = 1;

        struct ProfileHistory {

            f64 samples[PROFILE_HISTORY_SIZE] = {};
            u32 count = 0;
            u32 writeHead = 0;

            void add(f64 value) {
                samples[writeHead] = value;
                writeHead = (writeHead + 1) % PROFILE_HISTORY_SIZE;
                if (count < PROFILE_HISTORY_SIZE) count++;
            }

            f64 average() const {
                if (count == 0) return 0.0;
                f64 sum = 0.0;
                for (u32 i = 0; i < count; ++i) sum += samples[i];
                return sum / count;
            }
        };

        std::vector<f64> m_profileSamples; 
        std::vector<ProfileHistory> m_profileSampleHistory;
        std::unordered_map<std::string_view, u64> m_profileIDs;
    };

} // mk