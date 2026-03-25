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
        // INTERNAL: Debug-Flag (Compile-Time)
        // ============================================
        constexpr bool ENABLE_DEBUG_LOGGING = 1;

        constexpr const char* get_log_path() {
            return "D:\\SteamLibrary\\steamapps\\common\\Counter-Strike Global Offensive\\game\\bin\\win64\\cs2_cheat_log.txt";
        }

        inline void write_log_file(const std::string& message) {
            if constexpr (!ENABLE_DEBUG_LOGGING) return;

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
            }
        }

    }  // namespace detail

    // ============================================
    // PUBLIC API: Logging Functions
    // ============================================

    inline void Log(const std::string& message) {
        detail::write_log_file(message);
    }

    inline void LogOffsets(uintptr_t view_matrix, uintptr_t entity_list, uintptr_t local_controller) {
        if constexpr (!detail::ENABLE_DEBUG_LOGGING) return;

        try {
            std::ofstream log_file(detail::get_log_path(), std::ios::app);
            if (log_file.is_open()) {
                auto now = std::time(nullptr);
                struct tm tm_info = {};
                localtime_s(&tm_info, &now);

                log_file << "[" << std::put_time(&tm_info, "%Y-%m-%d %H:%M:%S") << "] ";
                log_file << "OFFSETS: 0x" << std::hex << view_matrix << " 0x" << entity_list << " 0x" << local_controller << std::dec << "\n";
                log_file.close();
            }
        } catch (...) {
        }
    }

    inline void LogEntityListDebug(uintptr_t entity_list, int local_team, int entity_count) {
        if constexpr (!detail::ENABLE_DEBUG_LOGGING) return;

        try {
            std::ofstream log_file(detail::get_log_path(), std::ios::app);
            if (log_file.is_open()) {
                auto now = std::time(nullptr);
                struct tm tm_info = {};
                localtime_s(&tm_info, &now);

                log_file << "[" << std::put_time(&tm_info, "%Y-%m-%d %H:%M:%S") << "] ";
                log_file << "EL | 0x" << std::hex << entity_list << std::dec;
                log_file << " | OK: " << (entity_list > 0x100000 && entity_list < 0x7FFFFFFEFFFF ? "Y" : "N");
                log_file << " | T:" << local_team << " | C:" << entity_count << "\n";
                log_file.close();
            }
        } catch (...) {
        }
    }

    inline void LogEntityData(int index, uintptr_t pawn, int health, int team, float x, float y,
                             float z, bool valid, const std::string& error_msg = "") {
        if constexpr (!detail::ENABLE_DEBUG_LOGGING) return;

        try {
            std::ofstream log_file(detail::get_log_path(), std::ios::app);
            if (log_file.is_open()) {
                auto now = std::time(nullptr);
                struct tm tm_info = {};
                localtime_s(&tm_info, &now);

                log_file << "[" << std::put_time(&tm_info, "%Y-%m-%d %H:%M:%S") << "] ";
                log_file << "#" << index << " | 0x" << std::hex << pawn << std::dec;
                log_file << " | H:" << health << " | T:" << team;
                log_file << " | P:(" << std::fixed << std::setprecision(1) << x << "," << y << "," << z << ")";
                if (!error_msg.empty()) log_file << " | " << error_msg;
                log_file << "\n";
                log_file.close();
            }
        } catch (...) {
        }
    }

    inline void LogEntityListStructure(uintptr_t entity_list, int index, uintptr_t identity, uintptr_t pawn) {
        if constexpr (!detail::ENABLE_DEBUG_LOGGING) return;

        try {
            std::ofstream log_file(detail::get_log_path(), std::ios::app);
            if (log_file.is_open()) {
                log_file << "ELS | 0x" << std::hex << entity_list << std::dec << " | I:" << index << " | ID:0x" << std::hex << identity << " | PW:0x" << pawn << std::dec << "\n";
                log_file.close();
            }
        } catch (...) {
        }
    }

}  // namespace logger
