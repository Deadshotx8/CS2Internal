#pragma once
#include <string>

namespace pattern::detail {
    // ============================================
    // PATTERN BUILDING - Obfuscation durch Aufsplitten
    // ============================================
    // Statt: const char* pattern = "48 8B ?? ?? ?? 48 85 C0 74 ??";
    // Besser: Build zur Runtime zusammen

    inline std::string build_view_matrix_pattern() {
        std::string p1 = "48 63 ";      // MOV + Sign-extend
        std::string p2 = "C1 ";          // Register
        std::string p3 = "48 8D 0D ";    // LEA
        std::string p4 = "? ? ? ? ";     // Displacement
        std::string p5 = "48 C1 E0 06 48 03 C1 C3";  // Shift and return
        return p1 + p2 + p3 + p4 + p5;
    }

    inline std::string build_entity_list_pattern() {
        std::string p1 = "B8 FF FF FF 7F ";
        std::string p2 = "89 45 B3 ";
        std::string p3 = "48 8B 05 ";
        std::string p4 = "? ? ? ? ";
        std::string p5 = "48 89 BC 24 F0 00 00 00";
        return p1 + p2 + p3 + p4 + p5;
    }

    inline std::string build_local_controller_pattern() {
        std::string p1 = "48 8D 0D ";
        std::string p2 = "? ? ? ? ";
        std::string p3 = "33 F6 4C 89 34 F9";
        return p1 + p2 + p3;
    }

    inline std::string build_calc_world_space_bones_pattern() {
        std::string p1 = "48 89 4C 24 ? ";
        std::string p2 = "55 53 56 57 41 54 41 55 41 56 41 57 ";
        std::string p3 = "B8 ? ? ? ? ";
        std::string p4 = "E8 ? ? ? ? ";
        std::string p5 = "48 2B E0 48 8D 6C 24 ? 48 8B 81";
        return p1 + p2 + p3 + p4 + p5;
    }

    inline std::string build_cgc_client_system_pattern() {
        std::string p1 = "48 8B 05 ? ? ? ? ";
        std::string p2 = "48 85 C0 75? ";
        std::string p3 = "53 48 83 EC 20 ";
        std::string p4 = "B9 48 01 00 00 ";
        std::string p5 = "E8";
        return p1 + p2 + p3 + p4 + p5;
    }

    inline std::string build_draw_aggregate_pattern() {
        std::string p1 = "48 8B C4 ";
        std::string p2 = "48 89 50 ? ";
        std::string p3 = "48 89 48 ? ";
        std::string p4 = "55 53 56 57 41 54 41 55 41 56 41 57 ";
        std::string p5 = "48 8D A8 ? ? ? ? ";
        std::string p6 = "48 81 EC ? ? ? ? ";
        std::string p7 = "0F 29 70";
        return p1 + p2 + p3 + p4 + p5 + p6 + p7;
    }

}  // namespace pattern::detail

namespace pattern {
    // PUBLIC API - Lazy-loaded patterns
    inline const char* get_view_matrix_pattern() {
        static std::string p;
        static bool init = (p = detail::build_view_matrix_pattern(), true);
        (void)init;
        return p.c_str();
    }

    inline const char* get_entity_list_pattern() {
        static std::string p;
        static bool init = (p = detail::build_entity_list_pattern(), true);
        (void)init;
        return p.c_str();
    }

    inline const char* get_local_controller_pattern() {
        static std::string p;
        static bool init = (p = detail::build_local_controller_pattern(), true);
        (void)init;
        return p.c_str();
    }

    inline const char* get_calc_world_space_bones_pattern() {
        static std::string p;
        static bool init = (p = detail::build_calc_world_space_bones_pattern(), true);
        (void)init;
        return p.c_str();
    }

    inline const char* get_cgc_client_system_pattern() {
        static std::string p;
        static bool init = (p = detail::build_cgc_client_system_pattern(), true);
        (void)init;
        return p.c_str();
    }

    inline const char* get_draw_aggregate_pattern() {
        static std::string p;
        static bool init = (p = detail::build_draw_aggregate_pattern(), true);
        (void)init;
        return p.c_str();
    }

}  // namespace pattern
