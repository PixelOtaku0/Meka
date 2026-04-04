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

			// Accululate timers
			m_instance->m_totalTime += m_instance->m_deltaTime;
			m_instance->m_frameCnt += 1;
		}
	}


	f64 Times::getTime() {
		return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count() / 1000.0;
	}
	f64 Times::getDeltaTime() {
		if (m_instance) return m_instance->m_deltaTime;
		return 0.0;
	}
	f64 Times::getActiveTime() {
		if (m_instance) return m_instance->m_totalTime;
		return 0.0;
	}



	ScopedTimer::ScopedTimer(const char* name) : name(name), start(Times::getTime()) {}
	ScopedTimer::~ScopedTimer() {
		std::cout << name << " took " << Times::getTime() - start << "s to execute\n";
	}

} // MK