#pragma once
#include <windows.h>
#include <chrono>
#include <random>
#include <cstdint>

namespace evasion {
    namespace detail {
        // ============================================
        // SLEEP OBFUSCATION
        // Versteckt Timing-Patterns vor Behavioral Analysis
        // ============================================

        // Pseudo-Random Seed (basierend auf Systemzeit)
        inline uint32_t get_random_seed() {
            return static_cast<uint32_t>(std::chrono::high_resolution_clock::now().time_since_epoch().count());
        }

        // Obfuscated Sleep (bricht Timing-Muster auf)
        inline void obfuscated_sleep(DWORD min_ms, DWORD max_ms) {
            static std::mt19937 rng(get_random_seed());
            std::uniform_int_distribution<DWORD> dist(min_ms, max_ms);
            Sleep(dist(rng));
        }

        // ============================================
        // ANTI-DEBUG CHECKS
        // ============================================

        inline bool is_debugger_present() {
            // Check 1: Windows API
            if (IsDebuggerPresent()) {
                return true;
            }

            // Check 2: PEB.BeingDebugged (via inline asm)
            #ifdef _WIN64
                uint64_t peb = __readgsqword(0x60);  // PEB Offset
                return (*reinterpret_cast<uint8_t*>(peb + 0x02) != 0);  // BeingDebugged
            #else
                uint32_t peb = __readfsdword(0x30);
                return (*reinterpret_cast<uint8_t*>(peb + 0x02) != 0);
            #endif
        }

        inline bool is_kernel_debugger_present() {
            // Check: Kernel Debugger
            DWORD flags = 0;
            __try {
                // Exception-basierter Check
                int x = 1 / (int)(IsDebuggerPresent() ? 0 : 1);
                (void)x;
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                flags = 1;
            }
            return flags != 0;
        }

        inline bool has_debugger_attached() {
            // Kombinierte Checks
            return is_debugger_present() || is_kernel_debugger_present();
        }

    }  // namespace detail

    // ============================================
    // PUBLIC API: Anti-Cheat Evasion
    // ============================================

    /// Obfuscated Sleep (min_ms...max_ms random delay)
    inline void sleep_obfuscated(DWORD min_ms = 50, DWORD max_ms = 200) {
        detail::obfuscated_sleep(min_ms, max_ms);
    }

    /// Check if debugger is attached
    inline bool has_debugger() {
        return detail::has_debugger_attached();
    }

    /// Skip execution if debugger (for testing)
    inline void check_and_exit_if_debugged() {
        if (has_debugger()) {
            ExitProcess(1);
        }
    }

}  // namespace evasion
