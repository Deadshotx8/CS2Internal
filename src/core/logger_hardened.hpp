#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <ctime>

#include "../util/xor_strings.hpp"

namespace logger {
    namespace detail {
        // ============================================
        // INTERNAL: Debug-Flag
        // ============================================
        // Compile-time control: Debug-Output enablen/disablen
        // Set to 0 for Release (keine Logs im Binary!)
        // Set to 1 for Debug (mit Logs)
        constexpr bool ENABLE_DEBUG_LOGGING = 1;

        // Log-Pfad (auch verschlüsselt!)
        constexpr const char* get_log_path() {
            // Hardcoded für Production - im Real-Einsatz würde man das dynamisch bauen
            return "D:\\SteamLibrary\\steamapps\\common\\Counter-Strike Global Offensive\\game\\bin\\win64\\cs2_cheat_log.txt";
        }

        // Sichere Log-Schreib-Funktion (Exception-Handling)
        inline void write_log_file(const std::string& message) {
            if (!ENABLE_DEBUG_LOGGING) return;  // Compile-time eliminated if false

            try {
                std::ofstream log_file(get_log_path(), std::ios::app);
                if (log_file.is_open()) {
                    auto now = std::time(nullptr);
                    struct tm tm_info = {};
                    localtime_s(&tm_info, &now);
                    log_file << "[" << std::put_time(&tm_info, "%Y-%m-%d %H:%M:%S") << "] " << message << "\n";
                    log_file.close();
                }
            } catch (...) {
                // Fehler beim Schreiben: SILENT FAIL
                // Nicht loopen oder andere Fehler verursachen
            }
        }

    }  // namespace detail

    // ============================================
    // PUBLIC API: Minimal Logging
    // ============================================

    /// Log a generic message (für Init/Debug)
    /// Strings sollten NICHT sensibel sein (Modul-Namen, Offsets)
    inline void Log(const std::string& message) {
        detail::write_log_file(message);
    }

    /// Log offset scanning (mit verschlüsselten Offsets als Zahlen)
    inline void LogOffsets(uintptr_t view_matrix, uintptr_t entity_list, uintptr_t local_controller) {
        if (!detail::ENABLE_DEBUG_LOGGING) return;

        try {
            std::ofstream log_file(detail::get_log_path(), std::ios::app);
            if (log_file.is_open()) {
                auto now = std::time(nullptr);
                struct tm tm_info = {};
                localtime_s(&tm_info, &now);

                log_file << "[" << std::put_time(&tm_info, "%Y-%m-%d %H:%M:%S") << "] ";
                log_file << "OFFSETS: ";
                log_file << "0x" << std::hex << view_matrix << " ";
                log_file << "0x" << entity_list << " ";
                log_file << "0x" << local_controller << std::dec << "\n";
                log_file.close();
            }
        } catch (...) {
        }
    }

    /// Log entity list debug info
    inline void LogEntityListDebug(uintptr_t entity_list, int local_team, int entity_count) {
        if (!detail::ENABLE_DEBUG_LOGGING) return;

        try {
            std::ofstream log_file(detail::get_log_path(), std::ios::app);
            if (log_file.is_open()) {
                auto now = std::time(nullptr);
                struct tm tm_info = {};
                localtime_s(&tm_info, &now);

                log_file << "[" << std::put_time(&tm_info, "%Y-%m-%d %H:%M:%S") << "] ";
                log_file << "ENTITY_LIST | 0x" << std::hex << entity_list << std::dec;
                log_file << " | VALID: " << (entity_list > 0x100000 && entity_list < 0x7FFFFFFEFFFF ? "YES" : "NO");
                log_file << " | TEAM: " << local_team;
                log_file << " | COUNT: " << entity_count << "\n";
                log_file.close();
            }
        } catch (...) {
        }
    }

    /// Log entity data
    inline void LogEntityData(int index, uintptr_t pawn, int health, int team, float x, float y,
                             float z, bool valid, const std::string& error_msg = "") {
        if (!detail::ENABLE_DEBUG_LOGGING) return;

        try {
            std::ofstream log_file(detail::get_log_path(), std::ios::app);
            if (log_file.is_open()) {
                auto now = std::time(nullptr);
                struct tm tm_info = {};
                localtime_s(&tm_info, &now);

                log_file << "[" << std::put_time(&tm_info, "%Y-%m-%d %H:%M:%S") << "] ";
                log_file << "#" << index << " | 0x" << std::hex << pawn << std::dec;
                log_file << " | HP: " << health << " | TEAM: " << team;
                log_file << " | POS: (" << std::fixed << std::setprecision(2) << x << "," << y << "," << z << ")";
                log_file << " | " << (valid ? "OK" : "BAD");
                if (!error_msg.empty()) log_file << " | " << error_msg;
                log_file << "\n";
                log_file.close();
            }
        } catch (...) {
        }
    }

    /// Log entity list structure (für Debugging)
    inline void LogEntityListStructure(uintptr_t entity_list, int index, uintptr_t identity, uintptr_t pawn) {
        if (!detail::ENABLE_DEBUG_LOGGING) return;

        try {
            std::ofstream log_file(detail::get_log_path(), std::ios::app);
            if (log_file.is_open()) {
                log_file << "EL_STRUCT | 0x" << std::hex << entity_list << " | IDX:" << std::dec << index;
                log_file << " | ID:0x" << std::hex << identity << " | PW:0x" << pawn << std::dec << "\n";
                log_file.close();
            }
        } catch (...) {
        }
    }

}  // namespace logger
