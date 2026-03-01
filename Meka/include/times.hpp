#pragma once

#include "config.hpp"
#include "application.hpp"

#define MakeScopedTimer ScopedTimer(__FUNCTION__)

namespace MK {

	struct ScopedTimer {

		const char* name = "";
		f64 start = 0.0;

		ScopedTimer(const char* name);
		~ScopedTimer();
	};

	class Times {
		friend class Application;
	public:

		static f64 getTime();													// Returns the current time since epoch. Uses 'chrono'
		static f64 getDeltaTime();												// Returns the delta time.
		static f64 getActiveTime();												// Returns the time since 'Times' was initialized.

	private:
		static void Init();														// Initialize TimeManager singleton
		static void Shutdown();													// Shutdown TimeManager singleton
		static void Update();

	private:
		Times() = default;
		static Times* m_instance;

		f64 m_totalTime = 0.0;													// Total time since start of program.
		f64 m_lastFrameTime = 0.0;												// start time of previous frame.
		f64 m_deltaTime = 0.0;													// time differance from last frame.

		u64 m_frameCnt = 0;														// the number of frames since start of program.
	};

} // MK