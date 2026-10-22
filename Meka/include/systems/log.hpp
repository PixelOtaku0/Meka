#pragma once

#include <core.hpp>

namespace mk {

	// forward declaration
	class Application;


	// 
	enum class LogLevel {
		TRACE,		// chatty details. will not be compiled in release/dist builds
		INFO,		// engine events (e.g. "loaded model 'X'")
		WARN,		// something is wrong, but the engine can keep running
		ERR			// fatal, engine will need to be stopped
	};


	//
	struct LogEntry {
		LogLevel level = LogLevel::TRACE;
		str time = "";
		str category = "";
		str message = "";
	};


	// ...
	class Logger {
		friend class Application;
	public:

		template<typename... Args>
		static void write(LogLevel level, const char* category, std::format_string<Args...> fmt, Args&&... args) {
			if (level < s_minLevel) return;
			submit(level, category, std::format(fmt, std::forward<Args>(args)...));
		}

		static void setMinLevel(LogLevel level) { s_minLevel = level; }				// Messages below this level are thrown away.

		static u64 count();															// how many lines are stored
		static LogEntry get(u64 index);												// a copy of line `index` (0 = the oldest)
		static void clear();														// throw away all the logs so far

	private:
		static void Init(path projectPath);											// call first thing in the Application
		static void Shutdown();														// call last thing in the Application
		static void submit(LogLevel level, const char* category, str message);		// submit a log

		static inline LogLevel s_minLevel = LogLevel::TRACE;
	};


#define MK_INFO(category, ...)	::mk::Logger::write(::mk::LogLevel::INFO,  category, __VA_ARGS__)
#define MK_WARN(category, ...)	::mk::Logger::write(::mk::LogLevel::WARN,  category, __VA_ARGS__)
#define MK_ERROR(category, ...)	::mk::Logger::write(::mk::LogLevel::ERR,   category, __VA_ARGS__)

// TRACE only exists in debug builds
#if defined(__DEBUG__) || defined(__MK_TRACE_ENABLED__)
	#define MK_TRACE(category, ...)	::mk::Logger::write(::mk::LogLevel::TRACE, category, __VA_ARGS__)
#else
	#define MK_TRACE(category, ...)	((void)0)
#endif


// Prints only the first time execution reaches this exact line. Perfect for warnings that would otherwise repeat every frame.
#define MK_LOG_WARN_ONCE(category, ...)															\
	do {																						\
		static bool mk_log_once = true;															\
		if (mk_log_once) { mk_log_once = false; MK_WARN(category, __VA_ARGS__); }				\
	} while (0)


// ASSERT only exists in debug builds
#if defined(__DEBUG__) || defined(__MK_ASSERT_ENABLED__)
	#define MK_ASSERT(x, category, ...)															\
	do {																						\
		if (!(x)) {																				\
			str msg = std::format(__VA_ARGS__);													\
			MK_ERROR("Assert", "{} in '{}' at line {}", msg, __FILE__, __LINE__);				\
			__debugbreak();																		\
		}																						\
	} while (0)
#else
	#define ASSERT(x, ...)
#endif

} // mk