#pragma once
#include <cstdint>  // für std::uint8_t
#include <cstddef>  // für std::size_t
#include <string>   // für std::string
#include <cstring>  // für std::memcpy

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

namespace sdk {
    // ============================================
    // Logging
    // ============================================
    void LogMem(const std::string& message);

    // ============================================
    // Padding Helper
    // ============================================
    template <std::size_t Size>
    class padding {
    private:
        std::uint8_t m_pad[Size];
    };

    // ============================================
    // Virtual Function Helper
    // ============================================
    template <class Function = void*, std::size_t Index>
    Function virtual_function_get(void* vmt) {
        return (*static_cast<Function**>(vmt))[Index];
    }

    // ============================================
    // Pattern Scanning & RIP Resolution
    // ============================================
    std::uint8_t* find_pattern(const char* module_name, const char* pattern);

    std::uint8_t* resolve_absolute_rip_address(std::uint8_t* instruction,
                                               std::size_t offset_to_displacemnt,
                                               std::size_t instruction_size);

    // ============================================
    // OBFUSCATED: Multiple Memory Access Variants
    // ============================================
    namespace detail {
        // Variant 1: Try/Except
        template <typename T>
        inline bool read_safe_v1(uintptr_t addr, T& out) {
            if (addr < 0x100000 || addr > 0x7FFFFFFEFFFF)
                return false;
            __try {
                out = *reinterpret_cast<T*>(addr);
                return true;
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                return false;
            }
        }

        // Variant 2: Memcpy-basiert
        template <typename T>
        inline bool read_safe_v2(uintptr_t addr, T& out) {
            if (addr < 0x100000 || addr > 0x7FFFFFFEFFFF)
                return false;
            __try {
                std::memcpy(&out, reinterpret_cast<const void*>(addr), sizeof(T));
                return true;
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                return false;
            }
        }

        // Variant 3: Volatile Access
        template <typename T>
        inline bool read_safe_v3(uintptr_t addr, T& out) {
            if (addr < 0x100000 || addr > 0x7FFFFFFEFFFF)
                return false;
            __try {
                volatile const T* ptr = reinterpret_cast<volatile const T*>(addr);
                out = *ptr;
                return true;
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                return false;
            }
        }
    }

    // ============================================
    // PUBLIC API: Safe Read (Default Variant)
    // ============================================
    template <typename T>
    inline bool safe_read(uintptr_t address, T& out) {
        return detail::read_safe_v1(address, out);
    }


    // Überladung: Safe Read für Puffer
    inline bool safe_read(uintptr_t address, void* buffer, std::size_t size) {
        if (address < 0x100000 || address > 0x7FFFFFFEFFFF)
            return false;
        __try {
            std::memcpy(buffer, reinterpret_cast<const void*>(address), size);
            return true;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            return false;
        }
    }

}  // namespace sdk
