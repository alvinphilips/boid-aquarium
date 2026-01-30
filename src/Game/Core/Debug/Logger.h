#pragma once

#include <Memory/Arena.h>

#define IRIS_CORE_LOGGER iris::core::debug::Logger::core_logger
#define IRIS_CLIENT_LOGGER iris::core::debug::Logger::client_logger

#define IRIS_CORE_LOGGER_DISABLED

#ifdef IRIS_CORE_LOGGER_DISABLED
#define IRIS_CORE_ERROR(msg, ...) (0)
#define IRIS_CORE_WARN(msg, ...) (0)
#define IRIS_CORE_INFO(msg, ...) (0)
#else
#define IRIS_CORE_ERROR(msg, ...) IRIS_CORE_LOGGER.error((msg), ##__VA_ARGS__)
#define IRIS_CORE_WARN(msg, ...) IRIS_CORE_LOGGER.warn((msg), ##__VA_ARGS__)
#define IRIS_CORE_INFO(msg, ...) IRIS_CORE_LOGGER.info((msg), ##__VA_ARGS__)
#endif

namespace iris::debug {
    enum class LogLevel {
        Info,
        Warning,
        Error,
    };

    class Logger {
    public:
        void error(const char* msg, ...);
        void warn(const char* msg, ...);
        void info(const char* msg, ...);
        void log(LogLevel level, const char* msg, ...);

        static Logger core_logger;
        static Logger client_logger;
    };
}
