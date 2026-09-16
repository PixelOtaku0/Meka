#include <systems/times.hpp>

namespace mk {

    Times* Times::m_instance = nullptr;

    void Times::Init() {
        if (!m_instance) {
            m_instance = new Times();
            m_instance->m_lastFrameTime = getTime();
        }
    }

    void Times::Shutdown() {
        if (m_instance) {
            delete m_instance;
            m_instance = nullptr;
        }
    }

    void Times::Update() {
        if (!m_instance) return;

        f64 currentTime = getTime();
        m_instance->m_deltaTimeUnclamped = std::max(currentTime - m_instance->m_lastFrameTime, 1e-9);
        m_instance->m_deltaTime = std::clamp(m_instance->m_deltaTimeUnclamped, 0.001, 0.0333);
        m_instance->m_lastFrameTime = currentTime;

        m_instance->m_totalTime += m_instance->m_deltaTime;
        m_instance->m_frameCnt++;
    }
    
    const TimeStep Times::getTimeStep() {
        return m_instance ? TimeStep( m_instance->m_deltaTime, m_instance->m_deltaTimeUnclamped ) : TimeStep();
    }
    f64 Times::getTime() {
        using namespace std::chrono;
        return duration<f64>(steady_clock::now().time_since_epoch()).count();
    }

    f64 Times::getDeltaTime() {
        return m_instance ? m_instance->m_deltaTime : 0.0;
    }

    f64 Times::getUnclampedDeltaTime() {
        return m_instance ? m_instance->m_deltaTimeUnclamped : 0.0;
    }

    f64 Times::getActiveTime() {
        return m_instance ? m_instance->m_totalTime : 0.0;
    }

    u64 Times::getOrCreateProfileID(std::string_view name) {
        auto it = m_profileIDs.find(name);
        if (it != m_profileIDs.end()) return it->second;

        u64 newID = m_profileIDs.size();
        m_profileIDs[name] = newID;
        m_profileSamples.resize((newID + 1) * 2, 0.0);
        m_profileSampleHistory.emplace_back();
        return newID;
    }

    const std::unordered_map<std::string_view, u64>* Times::getProfileIDs() {
        return m_instance ? &m_instance->m_profileIDs : nullptr;
    }

    f64 Times::getProfile(u64 id) {
        if (m_instance && id < m_instance->m_profileSampleHistory.size()) {
            return m_instance->m_profileSampleHistory[id].average();
        }
        return 0.0;
    }

    void Times::SwapBuffers() {
        if (!m_instance) return;

        m_instance->m_readIndex ^= 1;
        m_instance->m_writeIndex ^= 1;

        u64 totalProfiles = m_instance->m_profileIDs.size();
        for (u64 id = 0; id < totalProfiles; ++id) {
            f64 lastFrameValue = m_instance->m_profileSamples[id * 2 + m_instance->m_readIndex];
            m_instance->m_profileSampleHistory[id].add(lastFrameValue);

            // Reset write slot for upcoming frame
            m_instance->m_profileSamples[id * 2 + m_instance->m_writeIndex] = 0.0;
        }
    }

    Times::ScopeTimer::ScopeTimer(const char* name) : name(name) {
        startTime = Times::getTime();
    }

    Times::ScopeTimer::~ScopeTimer() {
        if (!m_instance) return;

        f64 elapsed = Times::getTime() - startTime;
        u64 id = m_instance->getOrCreateProfileID(name);
        m_instance->m_profileSamples[id * 2 + m_instance->m_writeIndex] += elapsed;
    }

} // mk