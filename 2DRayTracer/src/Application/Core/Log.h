#pragma once

#include <spdlog/spdlog.h>
#include <spdlog/fmt/ostr.h>

<<<<<<< Updated upstream
class Log {
=======
class  Log {
>>>>>>> Stashed changes
public:
	static void Init();

	inline static std::shared_ptr<spdlog::logger>& GetLogger() { return s_Logger; }

private:
	static std::shared_ptr<spdlog::logger> s_Logger;
};

/// Logger Macros
#define LOG_TRACE(...)	Log::GetLogger()->trace(__VA_ARGS__)
#define LOG_INFO(...)	Log::GetLogger()->info(__VA_ARGS__)
#define LOG_WARN(...)	Log::GetLogger()->warn(__VA_ARGS__)
#define LOG_ERROR(...)	Log::GetLogger()->error(__VA_ARGS__)
#define LOG_FATAL(...)	Log::GetLogger()->fatal(__VA_ARGS__)

#ifdef ENABLE_ASSERTS

    #if defined(_MSC_VER)
        #define DEBUG_BREAK() __debugbreak()
    #elif defined(__APPLE__) || defined(__clang__)
        #include <signal.h>
        #define DEBUG_BREAK() __builtin_debugtrap()
    #elif defined(__GNUC__)
        #define DEBUG_BREAK() __builtin_trap()
   #else
        #define DEBUG_BREAK() raise(SIGTRAP)
    #endif

    #define ASSERT(x, ...) do { \
        if (!(x)) { \
            LOG_ERROR("Assertion Failed: " __VA_ARGS__); \
            DEBUG_BREAK(); \
        } \
    } while (0)

#else
    #define ASSERT(x, ...)
#endif
