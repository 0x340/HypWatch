#pragma once

// <(headers)>
// clang-format off
#include <mmintrin.h>
#include <windows.h>
#include <winternl.h>
#include <intrin.h>
// clang-format on

// <(stl)>
#include <algorithm>
#include <any>
#include <array>
#include <atomic>
#include <bit>
#include <bitset>
#include <compare>
#include <concepts>
#include <expected>
#include <filesystem>
#include <functional>
#include <initializer_list>
#include <iterator>
#include <limits>
#include <map>
#include <memory>
#include <mutex>
#include <new>
#include <numbers>
#include <numeric>
#include <optional>
#include <ranges>
#include <ratio>
#include <scoped_allocator>
#include <set>
#include <shared_mutex>
#include <source_location>
#include <span>
#include <string_view>
#include <thread>
#include <tuple>
#include <type_traits>
#include <typeindex>
#include <typeinfo>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <version>
#include <print>

// <(c)>
#include <cassert>
#include <cctype>
#include <cfloat>
#include <climits>
#include <csetjmp>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <stdatomic.h>
#include <xmmintrin.h>

// <(macros)>
#if defined(__x86_64__) or defined(_M_AMD64) or defined(_M_X64)
#define _ARCH_X64
#elif defined(__i386) or defined(_M_IX86)
#define _ARCH_X86
#endif

#define _COMBINE_IMPL(x, y) x##y
#define _COMBINE(x, y) _COMBINE_IMPL(x, y)

#define _PAD(bytes)                                                                \
private:                                                                           \
    [[maybe_unused]] std::array<std::byte, bytes> _COMBINE(__pad_, __COUNTER__){}; \
                                                                                   \
public:

#define _CHECK_SIZE(type, size)                                                            \
    static_assert(sizeof(type) >= (size), #type " too small: sizeof(" #type ") < " #size); \
    static_assert(sizeof(type) <= (size), #type " too large: sizeof(" #type ") > " #size)

#if defined(__GNUC__) or defined(__clang__)
#define _CDECL __attribute__((cdecl))
#define _STDCALL __attribute__((stdcall))
#define _THISCALL __attribute__((thiscall))
#define _FASTCALL __attribute__((fastcall))
#define _VECTORCALL __attribute__((vectorcall))
#define _HIDDEN __attribute__((visibility("hidden")))
#define _NAKED __attribute__((naked))
#define _CONSTRUCTOR __attribute__((constructor))
#define _LIKE(x) __builtin_expect(static_cast<bool>(x), 1)
#define _UNLIKE(x) __builtin_expect(static_cast<bool>(x), 0)
#elif defined(_MSC_VER)
#define _CDECL __cdecl
#define _STDCALL __stdcall
#define _THISCALL __thiscall
#define _FASTCALL __fastcall
#define _VECTORCALL __vectorcall
#define _HIDDEN
#define _NAKED __declspec(naked)
#define _CONSTRUCTOR
#define _LIKE(x) static_cast<bool>(x)
#define _UNLIKE(x) static_cast<bool>(x)
#else
#define _CDECL
#define _STDCALL
#define _THISCALL
#define _FASTCALL
#define _VECTORCALL
#define _HIDDEN
#define _NAKED
#define _CONSTRUCTOR
#define _LIKE(x) static_cast<bool>(x)
#define _UNLIKE(x) static_cast<bool>(x)
#endif

#if defined(__GNUC__) or defined(__clang__)
#define _INLINE __attribute__((always_inline)) inline
#define _NOINLINE __attribute__((noinline))
#elif defined(_MSC_VER)
#define _INLINE __pragma(warning(suppress : 4714)) inline __forceinline
#define _NOINLINE __declspec(noinline)
#else
#define _INLINE inline
#define _NOINLINE
#endif

// <(typedefs)>
typedef signed char i8;
typedef short i16;
typedef int i32;
typedef long long i64;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef std::uintptr_t uptr;
typedef std::intptr_t iptr;
typedef std::size_t usize;

namespace module
{
    template <typename type_t, typename... compare_types_t>
    concept is_any_of = (std::same_as<type_t, compare_types_t> or ...);
}
