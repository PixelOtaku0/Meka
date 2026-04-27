#include <times.hpp>

namespace MK {

	// Initialize TimeManager Singleton
	Times* Times::m_instance = nullptr;

	void Times::Init() {
		if (m_instance == nullptr) {
			m_instance = new Times();
		}
	}
	void Times::Shutdown() {
		if (m_instance) {
			delete m_instance;
			m_instance = nullptr;
		}
	}

	void Times::Update() {
		if (m_instance) {
			// Update delta time
			f64 current_time = getTime();
			m_instance->m_deltaTime = std::clamp(current_time - m_instance->m_lastFrameTime, 0.001, 0.0333);		// clamp between 30FPS and 1000FPS
			m_instance->m_lastFrameTime = current_time;

			// Accumulate timers
			m_instance->m_totalTime += m_instance->m_deltaTime;
			m_instance->m_frameCnt += 1;
		}
	}


	f64 Times::getTime() {
		return std::chrono::duration<f64>(std::chrono::system_clock::now().time_since_epoch()).count();;
	}
	f64 Times::getDeltaTime() {
		if (m_instance) return m_instance->m_deltaTime;
		return 0.0;
	}
	f64 Times::getActiveTime() {
		if (m_instance) return m_instance->m_totalTime;
		return 0.0;
	}

	Times::ScopeTimer Times::makeProfile(const char* name) {
		return ScopeTimer(name);
	}
	const std::unordered_map<str, u64> Times::getProfileIDs() {
		if (m_instance) return m_instance->m_perfIDs;
		return {};
	}
	f64 Times::getProfile(u64 ID) {
		if (m_instance) {
			m_assert((ID < m_instance->m_perfIDs.size()), "PerfID out of range!");

			u64 storageIndex = (m_instance->m_activeIndex + 1) % 2;
			return m_instance->m_perfSamples[ID + storageIndex];
		}
		return 0.0;
	}
	void Times::SwapBuffers() {
		if (m_instance) {
			for (auto& [k, v] : m_instance->m_perfIDs) std::swap(m_instance->m_perfSamples[v], m_instance->m_perfSamples[v + 1]);
			m_instance->m_activeIndex = (m_instance->m_activeIndex + 1) % 2;
		}
	}

	Times::ScopeTimer::ScopeTimer(const str& name) : name(name) {
		start = (m_instance) ? Times::getTime() : 0.0f;
	}
	Times::ScopeTimer::~ScopeTimer() {
		if (m_instance) {
			auto& PerfIDs = m_instance->m_perfIDs;
			auto& PerfSamples = m_instance->m_perfSamples;

			// add perf sample if it doesn't exist yet
			if (PerfIDs.find(name) == PerfIDs.end()) {
				PerfIDs[name] = PerfSamples.size();
				PerfSamples.resize(PerfSamples.size() + 2, 0.0);
			}

			// update the perf sample in the current/inactive/back
			u64 storageIndex = (m_instance->m_activeIndex + 1) % 2;
			PerfSamples[PerfIDs[name] + storageIndex] = Times::getTime() - start;
		}
	}

} // MK