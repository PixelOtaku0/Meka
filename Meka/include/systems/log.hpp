#pragma once

#include <core.hpp>

namespace mk {

	// forward declaration
	class Application;

	// terminal color
	constexpr auto TERM_RESET		= "\033[0m";

	constexpr auto TERM_RED			= "\033[31m";
	constexpr auto TERM_GREEN		= "\033[32m";
	constexpr auto TERM_YELLOW		= "\033[33m";
	constexpr auto TERM_BLUE		= "\033[34m";
	constexpr auto TERM_MAGENTA		= "\033[35m";
	constexpr auto TERM_CYAN		= "\033[36m";
	constexpr auto TERM_GRAY		= "\033[90m";
	constexpr auto TERM_LRED		= "\033[1;31m";
	constexpr auto TERM_LGREEN		= "\033[1;32m";
	constexpr auto TERM_LYELLOW		= "\033[1;33m";
	constexpr auto TERM_LBLUE		= "\033[1;34m";
	constexpr auto TERM_LMAGENTA	= "\033[1;35m";
	constexpr auto TERM_LCYAN		= "\033[1;36m";

	constexpr auto TERM_BG_RED		= "\033[41m";
	constexpr auto TERM_BG_GREEN	= "\033[42m";
	constexpr auto TERM_BG_YELLOW	= "\033[43m";
	constexpr auto TERM_BG_BLUE		= "\033[44m";
	constexpr auto TERM_BG_MAGENTA	= "\033[45m";
	constexpr auto TERM_BG_CYAN		= "\033[46m";
	constexpr auto TERM_BG_LRED		= "\033[1;41m";
	constexpr auto TERM_BG_LGREEN	= "\033[1;42m";
	constexpr auto TERM_BG_LYELLOW	= "\033[1;43m";
	constexpr auto TERM_BG_LBLUE	= "\033[1;44m";
	constexpr auto TERM_BG_LMAGENTA	= "\033[1;45m";
	constexpr auto TERM_BG_LCYAN	= "\033[1;46m";


	enum class LogLevel {
		TRACE,		// chatty details, will not be compiled into dist builds
		INFO,		// engine events (e.g. "loaded model 'X'")
		WARN,		// something is wrong, but the engine can keep running
		ERR			// fatal, engine will need to be stopped
	};

	struct LogEntry {
		LogLevel level = LogLevel::TRACE;
		str time = "";
		str category = "";
		str message = "";
	};

	// The Log Manager
	class Logger {
		friend class Application;
	public:

		// create a new log (log to console then write to log file)
		template<typename... Args>
		static void write(LogLevel level, const char* category, std::format_string<Args...> fmt, Args&&... args) {
			submit(level, category, std::format(fmt, std::forward<Args>(args)...));
		}

		static u64 count();															// how many lines are stored
		static LogEntry get(u64 index);												// a copy of a log at a specific `index` (0 = the oldest)
		static void clear();														// throw away all the logs so far

	private:
		static void Init(path projectPath);											// call first thing in the Application
		static void Shutdown();														// call last thing in the Application
		static void submit(LogLevel level, const char* category, str message);		// submit a log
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
	#define MK_ASSERT(x, ...)
#endif

} // mk