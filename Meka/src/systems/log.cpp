#include <chrono>
#include <ctime>
#include <deque>
#include <filesystem>
#include <fstream>
#include <mutex>

#include <utils.hpp>
#include <systems/log.hpp>

#ifdef _WIN32
	#ifndef WIN32_LEAN_AND_MEAN
		#define WIN32_LEAN_AND_MEAN
	#endif
	#ifndef NOMINMAX
		#define NOMINMAX
	#endif
	#include <windows.h>
#endif

namespace mk {

	// ========================================================================================================	//
	//                                               STATIC DATA                                                //
	// ======================================================================================================== //


	// static data
	namespace {

		constexpr u64 MaxEntries = 200;			// how many lines the in-memory ring buffer keeps

		struct State {
			std::mutex mutex;					// logging could happen from multiple threads thats why imma use a mutex
			std::deque<LogEntry> entries;		// a queue of log entries. To be used for a console panel
			std::ofstream file;					// the log file
		};

		// A function-local static, so logging works even if something logs before Init() or during static initialization.
		State& state() {
			static State s;
			return s;
		}

		const char* levelName(LogLevel level) {
			switch (level) {
			case LogLevel::TRACE: return "TRACE";
			case LogLevel::INFO:  return "INFO ";
			case LogLevel::WARN:  return "WARN ";
			case LogLevel::ERR:   return "ERROR";
			}
			return "?????";
		}

		// ANSI color codes
		const char* levelColor(LogLevel level) {
			switch (level) {
			case LogLevel::TRACE: return "\x1b[90m";	// gray
			case LogLevel::INFO:  return "\x1b[0m";		// default
			case LogLevel::WARN:  return "\x1b[33m";	// yellow
			case LogLevel::ERR:   return "\x1b[31m";	// red
			}
			return "\x1b[0m";
		}

		// "14:03:21.057" (local time)
		str timestamp() {
			auto now = std::chrono::system_clock::now();
			std::time_t t = std::chrono::system_clock::to_time_t(now);

			std::tm tm = {};
#ifdef _WIN32
			localtime_s(&tm, &t);
#else
			localtime_r(&t, &tm);
#endif

			auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count() % 1000;
			return std::format("{:02}:{:02}:{:02}.{:03}", tm.tm_hour, tm.tm_min, tm.tm_sec, static_cast<int>(ms));
		}

	}


	// ========================================================================================================	//
	//                                                LOGGER STUFF                                              //
	// ======================================================================================================== //


	void Logger::Init(path projectPath) {

#ifdef _WIN32
		// Enable color codes on windows
		HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
		DWORD mode = 0;
		if (console != INVALID_HANDLE_VALUE && GetConsoleMode(console, &mode)) SetConsoleMode(console, mode | 0x0004);
#endif

		State& s = state();
		std::lock_guard lock(s.mutex);

		// Keep the previous run's log, it's the one you want to read after a crash.
		std::error_code ec;
		path logFile = projectPath / "log.txt";

		if (!logFile.parent_path().empty()) std::filesystem::create_directories(logFile.parent_path(), ec);
		if (std::filesystem::exists(logFile, ec)) {
			path previous = logFile;
			previous.replace_extension(".prev" + logFile.extension().string());
			std::filesystem::rename(logFile, previous, ec);
		}

		s.file.open(logFile, std::ios::out | std::ios::trunc);
	}

	void Logger::Shutdown() {
		State& s = state();
		std::lock_guard lock(s.mutex);
		if (s.file.is_open()) s.file.close();
	}

	void Logger::submit(LogLevel level, const char* category, str message) {

		LogEntry entry;
		entry.level = level;
		entry.time = timestamp();
		entry.category = category;
		entry.message = std::move(message);

		str line = std::format("[{}] [{}] [{}] {}", entry.time, levelName(level), entry.category, entry.message);

		State& s = state();
		std::lock_guard lock(s.mutex);

		// 1. print to the console
		std::cout << std::format("{}{}\x1b[0m", levelColor(level), line) << '\n';

		// 2. file. It's flushed on every line on purpose: if the engine crashes, the last lines are the ones you need.
		if (s.file.is_open()) {
			s.file << line << '\n';
			s.file.flush();
		}

		// 3. in-memory ring buffer for the in-engine console
		s.entries.push_back(std::move(entry));
		if (s.entries.size() > MaxEntries) s.entries.pop_front();
	}

	u64 Logger::count() {
		State& s = state();
		std::lock_guard lock(s.mutex);
		return s.entries.size();
	}

	LogEntry Logger::get(u64 index) {
		State& s = state();
		std::lock_guard lock(s.mutex);
		if (index >= s.entries.size()) return {};
		return s.entries[index];
	}

	void Logger::clear() {
		State& s = state();
		std::lock_guard lock(s.mutex);
		s.entries.clear();
	}

} // mk
