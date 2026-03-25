#pragma once
#include <cstddef>

namespace offsets::detail {
    // ============================================
    // OBFUSCATED: Offset Constants
    // Nicht direkt als Konstanten, sondern über Functions
    // ============================================

    // Pawn offsets
    inline constexpr std::ptrdiff_t get_pawn_m_ihealth() { return 0x354; }
    inline constexpr std::ptrdiff_t get_pawn_m_phealth_services() { return 0xB28; }
    inline constexpr std::ptrdiff_t get_pawn_m_pbody_component() { return 0x38; }
    inline constexpr std::ptrdiff_t get_pawn_m_hcontroller() { return 0x1478; }
    inline constexpr std::ptrdiff_t get_pawn_m_pgame_scene_node() { return 0x338; }

    // Controller offsets
    inline constexpr std::ptrdiff_t get_controller_m_iteam_num() { return 0x3F3; }
    inline constexpr std::ptrdiff_t get_controller_m_isz_player_name() { return 0x6F8; }
    inline constexpr std::ptrdiff_t get_controller_m_hplayer_pawn() { return 0x90C; }

    // Body offsets
    inline constexpr std::ptrdiff_t get_body_m_pscene_node() { return 0x28; }

    // SceneNode offsets
    inline constexpr std::ptrdiff_t get_scenenode_m_vec_abs_origin() { return 0xD0; }

    // EntityList offsets
    inline constexpr std::ptrdiff_t get_entity_list_chunk_base() { return 0x10; }
    inline constexpr std::ptrdiff_t get_entity_list_chunk_size() { return 0x78; }
    inline constexpr std::ptrdiff_t get_entity_identity_size() { return 0x10; }

    // Skeleton offsets
    inline constexpr std::ptrdiff_t get_skeleton_m_vec_bones() { return 0x80; }
    inline constexpr std::ptrdiff_t get_skeleton_bone_size() { return 0x20; }
    inline constexpr std::ptrdiff_t get_skeleton_m_n_bone_count() { return 0x78; }

}  // namespace offsets::detail

// ============================================
// PUBLIC API: Offset Getters
// ============================================
namespace offsets {
    namespace pawn {
        inline constexpr std::ptrdiff_t m_iHealth = detail::get_pawn_m_ihealth();
        inline constexpr std::ptrdiff_t m_pHealthServices = detail::get_pawn_m_phealth_services();
        inline constexpr std::ptrdiff_t m_pBodyComponent = detail::get_pawn_m_pbody_component();
        inline constexpr std::ptrdiff_t m_hController = detail::get_pawn_m_hcontroller();
        inline constexpr std::ptrdiff_t m_pGameSceneNode = detail::get_pawn_m_pgame_scene_node();
    }

    namespace controller {
        inline constexpr std::ptrdiff_t m_iTeamNum = detail::get_controller_m_iteam_num();
        inline constexpr std::ptrdiff_t m_iszPlayerName = detail::get_controller_m_isz_player_name();
        inline constexpr std::ptrdiff_t m_hPlayerPawn = detail::get_controller_m_hplayer_pawn();
    }

    namespace body {
        inline constexpr std::ptrdiff_t m_pSceneNode = detail::get_body_m_pscene_node();
    }

    namespace scenenode {
        inline constexpr std::ptrdiff_t m_vecAbsOrigin = detail::get_scenenode_m_vec_abs_origin();
    }

    namespace skeleton {
        inline constexpr std::ptrdiff_t m_vecBones = detail::get_skeleton_m_vec_bones();
        inline constexpr std::ptrdiff_t bone_size = detail::get_skeleton_bone_size();
        inline constexpr std::ptrdiff_t m_nBoneCount = detail::get_skeleton_m_n_bone_count();
    }

}  // namespace offsets
