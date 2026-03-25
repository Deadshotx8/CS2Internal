#pragma once
#include <cstdint>
#include <cstring>

namespace mem {
    namespace detail {
        // ============================================
        // INTERNAL: Multiple Memory Access Variants
        // Ziel: Keine einheitliche "SafeRead" Signatur
        // ============================================

        // Variant 1: Try/Except Pattern (für allgemeine Memory-Reads)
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

        // Variant 2: Memcpy-basiert (für größere Daten)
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

        // Variant 3: Volatile Access (gegen Compiler-Optimierungen)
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

        // Variant 4: Chained validation (extra checks)
        template <typename T>
        inline bool read_safe_v4(uintptr_t addr, T& out) {
            if (addr < 0x10000 || addr > 0x7FFFFFFFFFFF)  // Andere Grenzen
                return false;
            if ((addr & 0xFF) == 0)  // Reject aligned addresses (heuristic)
                return false;
            __try {
                out = *reinterpret_cast<T*>(addr);
                return true;
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                return false;
            }
        }

    }  // namespace detail

    // ============================================
    // PUBLIC API: Safe Read Functions
    // Rotate variants pro Modul
    // ============================================

    /// Allgemein: Standard SafeRead
    template <typename T>
    inline bool safe_read(uintptr_t addr, T& out) {
        return detail::read_safe_v1(addr, out);
    }

    /// ESP-Modul: Variant 2 (Memcpy-basiert)
    template <typename T>
    inline bool safe_read_esp(uintptr_t addr, T& out) {
        return detail::read_safe_v2(addr, out);
    }

    /// Chams-Modul: Variant 3 (Volatile)
    template <typename T>
    inline bool safe_read_chams(uintptr_t addr, T& out) {
        return detail::read_safe_v3(addr, out);
    }

    /// Entity-Access: Variant 4 (Chained validation)
    template <typename T>
    inline bool safe_read_entity(uintptr_t addr, T& out) {
        return detail::read_safe_v4(addr, out);
    }

}  // namespace mem
