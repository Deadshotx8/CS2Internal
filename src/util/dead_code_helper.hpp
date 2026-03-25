#pragma once
#include <windows.h>
#include <cstdint>
#include <random>
#include <chrono>

namespace dead_code {
    namespace detail {
        // ============================================
        // DEAD CODE INJECTION
        // Macht Pattern-Erkennung schwerer durch Junk-Code
        // ============================================

        // Pseudo-Random Generator (statisch, initialisiert mit Systemzeit)
        inline std::mt19937& get_prng() {
            static std::mt19937 rng(static_cast<uint32_t>(
                std::chrono::high_resolution_clock::now().time_since_epoch().count()
            ));
            return rng;
        }

        // Junk-Schleifen: Iteriert über sinnlose Operationen
        inline void inject_junk_loop(int iterations = 100) {
            volatile uint64_t x = 0;
            for (int i = 0; i < iterations; ++i) {
                x ^= (0xDEADBEEF + i);
                x = (x << 7) | (x >> 57);
            }
            (void)x;  // Verhindere Compiler-Optimierung
        }

        // Fake Computations: Sinnlose Berechnungen
        inline void inject_fake_computation() {
            volatile double d = 1.23456;
            volatile int i = 42;
            d *= i;
            d /= (i + 1);
            d = std::sqrt(d);
            (void)d;
        }

        // Junk Branches: Unmögliche Bedingungen
        inline void inject_junk_branch() {
            volatile uint32_t key = 0xC0FFEE;
            if (key == 0xDEADBEEF) {
                volatile int y = 1 / 0;  // Niemals ausgeführt
                (void)y;
            }
        }

        // Timing-Breaker: Kleine zufällige Verzögerungen
        inline void inject_timing_noise() {
            std::uniform_int_distribution<int> dist(1, 5);
            volatile int delay = dist(get_prng());
            for (volatile int i = 0; i < delay * 1000; ++i) {
                __asm { nop; }
            }
        }

    }  // namespace detail

    // ============================================
    // PUBLIC API: Dead Code Injection
    // ============================================

    /// Injiziere allgemeine Junk-Instruktionen
    inline void inject_junk() {
        detail::inject_junk_loop(50 + (rand() % 100));
    }

    /// Injiziere Fake Computation
    inline void inject_fake_computation() {
        detail::inject_fake_computation();
    }

    /// Injiziere Junk Branch
    inline void inject_junk_branch() {
        detail::inject_junk_branch();
    }

    /// Injiziere Timing Noise
    inline void inject_timing_noise() {
        detail::inject_timing_noise();
    }

    /// Kombinierte Junk-Injection (alles zusammen)
    inline void inject_all_junk() {
        detail::inject_junk_loop(75);
        detail::inject_fake_computation();
        detail::inject_junk_branch();
        detail::inject_timing_noise();
    }

}  // namespace dead_code
