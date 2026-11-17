#pragma once

#include <format>
#include <string_view>
#include <utility>

namespace Log {

enum class Level : uint8_t {
    Trace,
    Debug,
    Info,
    Warn,
    Err,
    Fatal,
};

void Init();
void Shutdown();
void SetLevel(Level lvl);
Level GetLevel() noexcept;

void Write(Level lvl, std::string_view msg) noexcept;

template <typename... Args>
void Logf(const Level lvl, std::format_string<Args...> fmt, Args&&... args) {
    if (lvl < GetLevel()) {
        return;
    }
    Write(lvl, std::format(fmt, std::forward<Args>(args)...));
}

}  // namespace Log

#define LOG_TRACE(...) ::Log::Logf(::Log::Level::Trace, __VA_ARGS__)
#define LOG_DEBUG(...) ::Log::Logf(::Log::Level::Debug, __VA_ARGS__)
#define LOG_INFO(...) ::Log::Logf(::Log::Level::Info, __VA_ARGS__)
#define LOG_WARN(...) ::Log::Logf(::Log::Level::Warn, __VA_ARGS__)
#define LOG_ERROR(...) ::Log::Logf(::Log::Level::Err, __VA_ARGS__)
#define LOG_FATAL(...) ::Log::Logf(::Log::Level::Fatal, __VA_ARGS__)

#ifdef LOG_STRIP_TRACE
#undef LOG_TRACE
#define LOG_TRACE(...) ((void)0)
#endif