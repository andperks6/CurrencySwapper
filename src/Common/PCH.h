#pragma once

#include "RE/Skyrim.h"
#include "SKSE/SKSE.h"
#include "REX/REX.h"

#include <unordered_set>
#include <fstream>
#include <spdlog/sinks/basic_file_sink.h>

#include "Plugin.h"

#define DLLEXPORT __declspec(dllexport)

// ---------------------------------------------------------------------------
// VR fork compatibility shims.
// Upstream builds against a newer CommonLibSSE than alandtse's CommonLibVR.
// These forward the newer API names to what CommonLibVR provides, so upstream
// sources merge with minimal changes.
// ---------------------------------------------------------------------------
#ifdef ERROR
#	undef ERROR
#endif
namespace REX
{
#define CS_REX_LOG_SHIM(a_name, a_level)                                           \
	template <class... Args>                                                       \
	inline void a_name(spdlog::format_string_t<Args...> a_fmt, Args&&... a_args)   \
	{                                                                              \
		spdlog::log(spdlog::level::a_level, a_fmt, std::forward<Args>(a_args)...); \
	}
	CS_REX_LOG_SHIM(TRACE, trace)
	CS_REX_LOG_SHIM(DEBUG, debug)
	CS_REX_LOG_SHIM(INFO, info)
	CS_REX_LOG_SHIM(WARN, warn)
	CS_REX_LOG_SHIM(ERROR, err)
	CS_REX_LOG_SHIM(CRITICAL, critical)
#undef CS_REX_LOG_SHIM

	[[noreturn]] inline void FAIL(std::string_view a_msg)
	{
		SKSE::stl::report_and_fail(a_msg);
	}

	template <class T>
	using TSingleton = Singleton<T>;
}

namespace REL
{
	template <stl::nttp::string S>
	using Pattern = decltype(make_pattern<S>());

	inline auto& GetTrampoline() { return SKSE::GetTrampoline(); }
}

namespace RE::SendHUDMessage
{
	// Same engine function as RE::DebugNotification (SE/VR ID 52050).
	inline void ShowHUDMessage(const char* a_notification, const char* a_soundToPlay = nullptr, bool a_cancelIfAlreadyQueued = true)
	{
		RE::DebugNotification(a_notification, a_soundToPlay, a_cancelIfAlreadyQueued);
	}
}

#ifndef NDEBUG
#define LOG_DEBUG(msg, ...) logger::DEBUG(msg, ##__VA_ARGS__)
#else
#define LOG_DEBUG(msg, ...)
#endif

namespace logger = REX;

using namespace std::literals;
namespace util
{
    [[nodiscard]] constexpr int ascii_tolower(int ch) noexcept
    {
        if (ch >= 'A' && ch <= 'Z')
            ch += 'a' - 'A';
        return ch;
    }

    struct iless
    {
        using is_transparent = int;

        template <std::ranges::contiguous_range S1, std::ranges::contiguous_range S2>
            requires(
        std::is_same_v<std::ranges::range_value_t<S1>, char>&&
            std::is_same_v<std::ranges::range_value_t<S2>, char>)
            constexpr bool operator()(S1&& a_str1, S2&& a_str2) const
        {
            std::size_t count = std::ranges::size(a_str2);
            const std::size_t len1 = std::ranges::size(a_str1);
            const bool shorter = len1 < count;
            if (shorter)
                count = len1;

            if (count) {
                const char* p1 = std::ranges::data(a_str1);
                const char* p2 = std::ranges::data(a_str2);

                do {
                    const int ch1 = ascii_tolower(*p1++);
                    const int ch2 = ascii_tolower(*p2++);
                    if (ch1 != ch2)
                        return ch1 < ch2;
                } while (--count);
            }

            return shorter;
        }
    };

    template <class T>
    using istring_map = std::map<std::string, T, iless>;
}

namespace stl {
    template <typename R, typename... Args>
    inline std::uintptr_t function_ptr(R(*fn)(Args...))
    {
        return reinterpret_cast<std::uintptr_t>(fn);
    }

    template <typename Class, typename R, typename... Args>
    inline std::uintptr_t function_ptr(R(Class::* fn)(Args...))
    {
        return reinterpret_cast<std::uintptr_t>((void*&)fn);
    }
}

// Used as a compile guard in certain templated function (see INISettings.h, if present)
template <class T>
inline constexpr bool always_false = false;

#define SECTION_SEPARATOR logger::INFO("=========================================================="sv)

#ifdef SKYRIM_AE
#	define OFFSET(se, ae) ae
#	define OFFSET_3(se, ae, vr) ae
#else
#	define OFFSET(se, ae) se
#	define OFFSET_3(se, ae, vr) se
#endif