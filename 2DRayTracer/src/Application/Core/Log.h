#pragma once

#include <spdlog/spdlog.h>
#include <spdlog/fmt/ostr.h>

class RT_API Log {
public:
	static void Init();

	inline static std::shared_ptr<spdlog::logger>& GetCoreLogger() { return s_CoreLogger; }
    inline static std::shared_ptr<spdlog::logger>& GetClientLogger() { return s_ClientLogger; }

private:
    static std::shared_ptr<spdlog::logger> s_CoreLogger;
    static std::shared_ptr<spdlog::logger> s_ClientLogger;
};

/// Logger Macros
#define LOG_CORE_TRACE(...)	Log::GetCoreLogger()->trace(__VA_ARGS__)
#define LOG_CORE_INFO(...)	Log::GetCoreLogger()->info(__VA_ARGS__)
#define LOG_CORE_WARN(...)	Log::GetCoreLogger()->warn(__VA_ARGS__)
#define LOG_CORE_ERROR(...)	Log::GetCoreLogger()->error(__VA_ARGS__)
#define LOG_CORE_FATAL(...)	Log::GetCoreLogger()->fatal(__VA_ARGS__)

#define LOG_TRACE(...)	Log::GetClientLogger()->trace(__VA_ARGS__)
#define LOG_INFO(...)	Log::GetClientLogger()->info(__VA_ARGS__)
#define LOG_WARN(...)	Log::GetClientLogger()->warn(__VA_ARGS__)
#define LOG_ERROR(...)	Log::GetClientLogger()->error(__VA_ARGS__)
#define LOG_FATAL(...)	Log::GetClientLogger()->fatal(__VA_ARGS__)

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

    #define ASSERT_CORE(x, ...) do { \
        if (!(x)) { \
            LOG_CORE_ERROR("Assertion Failed: " __VA_ARGS__); \
            DEBUG_BREAK(); \
        } \
    } while (0)

    #define ASSERT(x, ...) do { \
            if (!(x)) { \
                LOG_ERROR("Assertion Failed: " __VA_ARGS__); \
                DEBUG_BREAK(); \
            } \
        } while (0)

#else
    #define ASSERT_CORE(x, ...)
    #define ASSERT(x, ...)
#endif
