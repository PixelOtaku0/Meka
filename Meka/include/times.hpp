#pragma once

#include "config.hpp"
#include "application.hpp"

// Make a scoped timer within 'Times' with the current function's function signature as a name.
#define MakeScopedTimer Times::makeProfile(__FUNCSIG__)

namespace MK {

	// The Meka Global Time Manager.
	class Times {

		// Records the time from it's creation to it's destruction in 'Times'
		struct  ScopeTimer {
			str name = "ScopeTimer";
			f64 start = 0.0;

			ScopeTimer(const str& name);
			~ScopeTimer();
		};

		friend struct ScopeTimer;
		friend class Application;

	public:

		static f64 getTime();													// Returns the current time since epoch. Uses 'chrono'
		static f64 getDeltaTime();												// Returns the delta time.
		static f64 getActiveTime();												// Returns the time since 'Times' was initialized.

		static ScopeTimer makeProfile(const char* name);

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

		std::unordered_map<str, f64> m_perfIDs;									// performance sample IDs

	};

} // MK