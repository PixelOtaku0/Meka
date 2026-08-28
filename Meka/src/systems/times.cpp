#include <systems/times.hpp>

namespace mk {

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
			m_instance->m_deltaTimeUnclamped = std::max(current_time - m_instance->m_lastFrameTime, 1e-30);
			m_instance->m_deltaTime = std::clamp(m_instance->m_deltaTimeUnclamped, 0.001, 0.0333);		// clamp between 30FPS and 1000FPS
			m_instance->m_lastFrameTime = current_time;

			// Accumulate timers
			m_instance->m_totalTime += m_instance->m_deltaTime;
			m_instance->m_frameCnt += 1;
		}
	}


	f64 Times::getTime() {
		return std::chrono::duration<f64>(std::chrono::steady_clock::now().time_since_epoch()).count();
	}
	f64 Times::getDeltaTime() {
		if (m_instance) return m_instance->m_deltaTime;
		return 0.0;
	}
	f64 Times::getActiveTime() {
		if (m_instance) return m_instance->m_totalTime;
		return 0.0;
	}
	f64 Times::getUnclampedDeltaTime() {
		if (m_instance) return m_instance->m_deltaTimeUnclamped;
		return 0.0;
	}

	Times::ScopeTimer Times::makeProfile(const char* name) {
		return ScopeTimer(name);
	}
	const std::unordered_map<str, u64>* Times::getProfileIDs() {
		if (m_instance) return &(m_instance->m_profileIDs);
		return nullptr;
	}
	f64 Times::getProfile(u64 id) {
		if (m_instance) {
			ASSERT(((id * 2) < m_instance->m_profileSamples.size()), "PerfID out of range!");

			// generate smoothed profile
			auto& ProfileHistoryBuffer = m_instance->m_profileSampleHistory[id];
			if (ProfileHistoryBuffer.size() == 0) return 0.0;

			f64 sum = 0.0;
			for (auto& value : ProfileHistoryBuffer) {
				sum += value;
			}

			// return arithmetic mean/average of the values in the history buffer.
			return sum / ProfileHistoryBuffer.size();
		}
		return 0.0;
	}
	void Times::SwapBuffers() {
		if (m_instance) {

			// swap read and write index
			m_instance->m_readIndex ^= 1;
			m_instance->m_writeIndex ^= 1;

			// update buffer values
			for (u64 id = 0; (id * 2) < m_instance->m_profileSamples.size(); id++) {

				// 1. reset write buffer
				m_instance->m_profileSamples[id * 2 + m_instance->m_writeIndex] = 0.0f;

				// 2. save read data in history buffer
				auto& ProfileHistoryBuffer = m_instance->m_profileSampleHistory[id];

				// add current read value to the history buffer. no need to validate ID, it's already been done.
				ProfileHistoryBuffer.push_back(m_instance->m_profileSamples[id * 2 + m_instance->m_readIndex]);

				// if history buffer size is above maximum, remove the least recent profile.
				if (ProfileHistoryBuffer.size() > profileSampleHistorySize) {
					ProfileHistoryBuffer.erase(ProfileHistoryBuffer.begin());
				}
			}
		}
	}

	Times::ScopeTimer::ScopeTimer(const str& name) : name(name) {
		start = (m_instance) ? Times::getTime() : 0.0f;
	}
	Times::ScopeTimer::~ScopeTimer() {
		if (m_instance) {

			auto& ProfileIDs = m_instance->m_profileIDs;
			auto& ProfileSamples = m_instance->m_profileSamples;
			auto& ProfileHistory = m_instance->m_profileSampleHistory;

			// add perf sample if it doesn't exist yet
			if (ProfileIDs.find(name) == ProfileIDs.end()) {
				ProfileIDs[name] = static_cast<u64>(ProfileSamples.size() / 2);		// return to the new perfID
				ProfileSamples.resize(ProfileSamples.size() + 2, 0.0);				// resize perfSample array size such that there's two extra slots for the new perfID
				ProfileHistory.emplace_back().reserve(profileSampleHistorySize);
			}

			// update the perf sample in the current/inactive/back. Add because the function may be called multiple times in a frame.
			f64 end = Times::getTime();
			ProfileSamples[ProfileIDs[name] * 2 + m_instance->m_writeIndex] += ( end - start );
		}
	}

} // mk