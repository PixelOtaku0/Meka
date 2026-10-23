#include <systems/times.hpp>

namespace mk {

    // ========================================================================================================	//
    //                                               STATIC DATA                                                //
    // ======================================================================================================== //

    namespace {

        // The number of samples each profile history thingy should keep
        constexpr u64 PROFILE_HISTORY_SIZE = 8;

        // The values of a certain profile over the past few frames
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

        // The Times' static state
        struct State {

            b8 initialized = false;					                // has Times been initialized???

            u8 readIndex = 0;                                       // The index to write data to (into profile samples)
            u8 writeIndex = 1;                                      // The index to red data from (into profile samples)

            u32 timeScale = 1.0f;                                   // scales the delta time in order to speed up or slow down the game time. 0.0 pauses the game

            f64 totalTime = 0.0;                                    // The total game time (the sum of all the deltas)
            f64 lastFrameTime = 0.0;                                // The real time since the last frame
            f64 deltaTimeUnclamped = 0.0;                           // The real delta time clamped between 0.001 and 0.033
            f64 deltaTime = 0.0;                                    // The game delta time
            u64 frameCnt = 0;                                       // The number of frames since the start of the application

            std::vector<f64> profileSamples;                        // The profiler data. All the times are arranged as follows: read and write values are at "2N + (writeIndex)" and "2N + (readIndex)" respectively
            std::vector<ProfileHistory> profileSampleHistory;       // The profile histories over the past few frames. Used to calculate average times
            std::unordered_map<std::string_view, u64> profileIDs;   // A map of str to ID, used for getting the index of the profile ID in the profileSamples vector

        };

        // Returns Times' static state
        State& state() {
            static State s;
            return s;
        }

        // Is Times initialized???
        bool initialized() {
            return state().initialized;
        }
    }

    // ========================================================================================================	//
    //                                                 TIMES STUFF                                              //
    // ======================================================================================================== //

    void Times::Init() {
        if (initialized()) return;
        auto& s = state();
        s.initialized = true;
        s.lastFrameTime = getTime();
    }

    void Times::Shutdown() {
        if (!initialized()) return;
        auto& s = state();
    }

    void Times::Update() {
        if (!initialized()) return;
        auto& s = state();

        f64 currentTime = getTime();
        s.deltaTimeUnclamped = std::max(currentTime - s.lastFrameTime, 1e-9);
        s.deltaTime = s.timeScale * std::clamp(s.deltaTimeUnclamped, 0.001, 0.0333);
        s.lastFrameTime = currentTime;

        s.totalTime += s.deltaTime;
        s.frameCnt++;
    }
    
    const TimeStep Times::getTimeStep() {
        return initialized() ? TimeStep( state().deltaTime, state().deltaTimeUnclamped ) : TimeStep();
    }
    f64 Times::getTime() {
        using namespace std::chrono;
        return duration<f64>(steady_clock::now().time_since_epoch()).count();
    }

    f64 Times::getDeltaTime() {
        return initialized() ? state().deltaTime : 0.0;
    }

    f64 Times::getUnclampedDeltaTime() {
        return initialized() ? state().deltaTimeUnclamped : 0.0;
    }

    f64 Times::getActiveTime() {
        return initialized() ? state().totalTime : 0.0;
    }

    void Times::setTimeScale(u32 scale) {
        if (initialized()) state().timeScale = scale;
    }
    u32 Times::getTimeScale() {
        return initialized() ? state().timeScale : 1.0;
    }

    u64 Times::getOrCreateProfileID(std::string_view name) {
        if (!initialized()) return 0.0;
        auto& s = state();

        auto it = s.profileIDs.find(name);
        if (it != s.profileIDs.end()) return it->second;

        u64 newID = s.profileIDs.size();
        s.profileIDs[name] = newID;
        s.profileSamples.resize((newID + 1) * 2, 0.0);
        s.profileSampleHistory.emplace_back();
        return newID;
    }

    const std::unordered_map<std::string_view, u64>* Times::getProfileIDs() {
        return initialized() ? &(state().profileIDs) : nullptr;
    }

    f64 Times::getProfile(u64 id) {
        if (!initialized()) return 0.0;
        auto& s = state();
        return (id < s.profileSampleHistory.size()) ? s.profileSampleHistory[id].average() : 0.0;
    }

    void Times::SwapBuffers() {
        if (!initialized()) return;
        auto& s = state();

        s.readIndex ^= 1;
        s.writeIndex ^= 1;

        u64 totalProfiles = s.profileIDs.size();
        for (u64 id = 0; id < totalProfiles; ++id) {
            f64 lastFrameValue = s.profileSamples[id * 2 + s.readIndex];
            s.profileSampleHistory[id].add(lastFrameValue);

            // Reset write slot for upcoming frame
            s.profileSamples[id * 2 + s.writeIndex] = 0.0;
        }
    }

    Times::ScopeTimer::ScopeTimer(const char* name) : name(name) {
        startTime = Times::getTime();
    }

    Times::ScopeTimer::~ScopeTimer() {
        if (!initialized()) return;
        auto& s = state();

        f64 elapsed = Times::getTime() - startTime;
        u64 id = Times::getOrCreateProfileID(name);
        s.profileSamples[id * 2 + s.writeIndex] += elapsed;
    }

} // mk