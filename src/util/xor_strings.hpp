#pragma once
#include <cstddef>

namespace util::detail {
    // ============================================
    // XOR ENCRYPTION
    // ============================================

    // Simple XOR key - nicht kritisch, aber nicht 0xAA oder 0x00
    constexpr unsigned char XOR_KEY = 0x5A;

    // Compile-time XOR für String-Literals
    template <std::size_t N>
    constexpr void xor_string(char (&buf)[N]) {
        for (std::size_t i = 0; i < N - 1; ++i) {
            buf[i] ^= XOR_KEY;
        }
    }

}  // namespace util::detail

// ============================================
// MACRO: Verschlüsselte Strings
// ============================================
// Usage: const char* s = ENC_STR("client.dll");

#define ENC_STR(lit) []() noexcept { \
    static char buf[] = lit;         \
    static bool initialized = [&]() { \
        util::detail::xor_string(buf); \
        return true; \
    }(); \
    (void)initialized; \
    return static_cast<const char*>(buf); \
}()

// ============================================
// MACRO: Verschlüsselte Wide Strings (für Windows APIs)
// ============================================
#define ENC_WSTR(lit) []() noexcept { \
    static wchar_t buf[] = lit;      \
    static bool initialized = [&]() { \
        for (std::size_t i = 0; buf[i]; ++i) { \
            buf[i] ^= 0x5A5A; \
        } \
        return true; \
    }(); \
    (void)initialized; \
    return static_cast<const wchar_t*>(buf); \
}()
