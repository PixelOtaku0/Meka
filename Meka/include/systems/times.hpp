#pragma once

#include <systems/application.hpp>

#include <core.hpp>

// Make a scoped timer within 'Times' with the current function's function signature as a name. TODO: make it prettier.
#define ProfileScope() Times::ScopeTimer __scopeTimer__##__LINE__ = Times::makeProfile(__FUNC__)

// TODO: Rework a lot of this because I'm not too sure whether or not this actually works or not

namespace mk {

	// time step. TODO: finish this
	struct TimeStep {

	private:
		f64 asFloat = 0.0;
	};

	// TODO: I might want to adjust this?
	static constexpr u64 profileSampleHistorySize = 8;

	// The Meka Global Time Manager.
	class Times {
		friend struct ScopeTimer;
		friend class Application;
	public:
		
		// Generates a profile sample
		struct  ScopeTimer {
			str name = "ScopeTimer";
			f64 start = 0.0;

			ScopeTimer(const str& name);
			~ScopeTimer();
		};

		static f64 getTime();													// Returns the current time since epoch. Uses 'chrono'
		static f64 getDeltaTime();												// Returns the delta time.
		static f64 getUnclampedDeltaTime();										// Returns the delta time (That is not clamped between 0.001 and 0.033)
		static f64 getActiveTime();												// Returns the time since 'Times' was initialized.


		static ScopeTimer makeProfile(const char* name);						// create a new profile
		static const std::unordered_map<str, u64>* getProfileIDs();				// 
		static f64 getProfile(u64 ID);
		static void SwapBuffers();

	private:
		static void Init();														// Initialize TimeManager singleton
		static void Shutdown();													// Shutdown TimeManager singleton
		static void Update();
		

	private:
		Times() = default;
		static Times* m_instance;

		f64 m_totalTime = 0.0;													// Total time since start of program.
		f64 m_lastFrameTime = 0.0;												// start time of previous frame.
		f64 m_deltaTimeUnclamped = 0.0f;										// time difference from last frame but NOT clamped
		f64 m_deltaTime = 0.0;													// time differance from last frame.
		u64 m_frameCnt = 0;														// the number of frames since start of program.

		u8 m_readIndex = 0;														// index of buffer to be read from.
		u8 m_writeIndex = 1;													// index of buffer to store to.
		std::vector<f64> m_profileSamples = {};									// perf sample values for both 'active' and 'storage' buffers.
		std::vector<std::vector<f64>> m_profileSampleHistory = {};				// perf sample history.
		std::unordered_map<str, u64> m_profileIDs = {};							// string to perf sample index.
	};

} // mk