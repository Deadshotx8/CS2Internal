#pragma once

#include <cstddef>
#include <cstdint>

namespace cs2_dumper {
    namespace offsets {
        // Module: client.dll
        namespace client_dll {
            constexpr std::ptrdiff_t dwCSGOInput = 0x2319FC0;
            constexpr std::ptrdiff_t dwEntityList = 0x24AF268;        // CEntityIdentity**
            constexpr std::ptrdiff_t dwGameEntitySystem = 0x24AF268;  // CGameEntitySystem*
            constexpr std::ptrdiff_t dwGameEntitySystem_highestEntityIndex = 0x20A0;
            constexpr std::ptrdiff_t dwLocalPlayerPawn = 0x2069B50;
            constexpr std::ptrdiff_t dwViewMatrix = 0x230FF20;
            // ... weitere dumper-offsets falls benötigt
        }  // namespace client_dll
    }  // namespace offsets
}  // namespace cs2_dumper

// --- SOURCE 2 KOMPONENTEN-STRUKTUR ---
namespace offsets {

    // Offsets direkt im Pawn (C_CSPlayerPawn)
    namespace pawn {
        constexpr std::ptrdiff_t m_iHealth = 0x354;
        constexpr std::ptrdiff_t m_pHealthServices = 0xB28;  // Pointer zu CPlayer_HealthServices
        constexpr std::ptrdiff_t m_pBodyComponent = 0x38;    // Pointer zu CBodyComponent
        constexpr std::ptrdiff_t m_hController = 0x1478;     // Handle zum Controller
        constexpr std::ptrdiff_t m_pGameSceneNode = 0x338;   // GameSceneNode für Bone-Access
    }  // namespace pawn

    // Offsets in C_CSPlayerController
    namespace controller {
        constexpr std::ptrdiff_t m_iTeamNum = 0x3F3;       // Teamzugehörigkeit
        constexpr std::ptrdiff_t m_iszPlayerName = 0x6F8;  // Spielername
        constexpr std::ptrdiff_t m_hPlayerPawn = 0x90C;    // CHandle<C_CSPlayerPawn>
    }  // namespace controller

    // Offsets in CBodyComponent / SceneNode
    namespace body {
        constexpr std::ptrdiff_t m_pSceneNode = 0x28;  // Pointer zur SceneNode
    }

    namespace scenenode {
        constexpr std::ptrdiff_t m_vecAbsOrigin = 0xD0;  // Absolute Welt-Position
    }

    // ============================================
    // INTERNAL: Private Dynamic Offsets
    // ============================================
    namespace detail {
        namespace dynamic_offsets {
            // Runtime-gefundene Adressen (PRIVAT)
            inline uintptr_t view_matrix = 0;
            inline uintptr_t entity_list = 0;
            inline uintptr_t local_controller = 0;
            inline uintptr_t calculate_world_space_bones = 0;
            inline uintptr_t cgc_client_system_get_instance = 0;
            inline uintptr_t cgc_client_find_so_cache = 0;
            inline uintptr_t cecon_item_create_instance = 0;
            inline uintptr_t cecon_item_set_dynamic_attribute = 0;
            inline uintptr_t ccs_inventory_manager_get_instance = 0;
            inline uintptr_t create_base_type_cache = 0;
            inline uintptr_t draw_aggregate_scene_object_array = 0;
        }  // namespace dynamic_offsets
    }  // namespace detail

    // ============================================
    // PUBLIC API: Safe Offset Getters
    // ============================================
    inline uintptr_t GetViewMatrix() {
        return detail::dynamic_offsets::view_matrix;
    }
    inline void SetViewMatrix(uintptr_t addr) {
        detail::dynamic_offsets::view_matrix = addr;
    }

    inline uintptr_t GetEntityList() {
        return detail::dynamic_offsets::entity_list;
    }
    inline void SetEntityList(uintptr_t addr) {
        detail::dynamic_offsets::entity_list = addr;
    }

    inline uintptr_t GetLocalController() {
        return detail::dynamic_offsets::local_controller;
    }
    inline void SetLocalController(uintptr_t addr) {
        detail::dynamic_offsets::local_controller = addr;
    }

    inline uintptr_t GetCalculateWorldSpaceBones() {
        return detail::dynamic_offsets::calculate_world_space_bones;
    }
    inline void SetCalculateWorldSpaceBones(uintptr_t addr) {
        detail::dynamic_offsets::calculate_world_space_bones = addr;
    }

    inline uintptr_t GetDrawAggregateSceneObjectArray() {
        return detail::dynamic_offsets::draw_aggregate_scene_object_array;
    }
    inline void SetDrawAggregateSceneObjectArray(uintptr_t addr) {
        detail::dynamic_offsets::draw_aggregate_scene_object_array = addr;
    }

namespace signatures {
        // Bestehende Pattern (CLIENT.DLL)
        inline const char* ViewMatrix = "48 63 C1 48 8D 0D ? ? ? ? 48 C1 E0 06 48 03 C1 C3";  // CLIENT.DLL
        inline const char* EntityList =
            "B8 FF FF FF 7F 89 45 B3 48 8B 05 ? ? ? ? 48 89 BC 24 F0 00 00 00";  // CLIENT.DLL
        inline const char* LocalController = "48 8D 0D ? ? ? ? 33 F6 4C 89 34 F9";  // CLIENT.DLL

        // NEU: Bone Calculation (CLIENT.DLL - CSkeletonInstance::CalculateWorldSpaceBones)
        inline const char* CalculateWorldSpaceBones =
            "48 89 4C 24 ? 55 53 56 57 41 54 41 55 41 56 41 57 B8 ? ? ? ? E8 ? ? ? ? 48 2B E0 48 "
            "8D 6C 24 ? 48 8B 81";  // CLIENT.DLL

        // NEU: Inventory & Skinchanger Pattern - KORRIGIERTE LEERZEICHEN
        // CGCClientSystem::GetInstance (ENGINE.DLL)
        inline const char* CGCClientSystem_GetInstance =
            "48 8B 05 ? ? ? ? 48 85 C0 75? 53 48 83 EC 20 B9 48 01 00 00 E8";
        // CGCClient::FindSOCache (ENGINE.DLL)
        inline const char* CGCClient_FindSOCache = "48 8B F0 48 85 C0 74 ? 4C 8B";
        // CEconItem::CreateInstance (GC.DLL)
        inline const char* CEconItem_CreateInstance =
            "48 83 EC 28 B9 48 00 00 00 E8 ? ? ? ? 48 85";
        // CEconItem::SetDynamicAttributeValue (GC.DLL)
        inline const char* CEconItem_SetDynamicAttributeValue =
            "48 89 6C 24 ? 57 41 56 41 57 48 81 EC ? ? ? ? 48 8B FA C7 44 24";
        // CCSInventoryManager::GetInstance (CLIENT.DLL)
        inline const char* CCSInventoryManager_GetInstance = "48 8D 05 ? ? ? ? C3";
        // CreateBaseTypeCache (GC.DLL)
        inline const char* CreateBaseTypeCache = "40 53 48 83 EC ? 4C 8B 49? 44 8B D2";

        // NEU: Rendering / Chams (SCENESYSTEM.DLL)
        // DrawAggregateSceneObjectArray (SCENESYSTEM.DLL)
        inline const char* DrawAggregateSceneObjectArray =
            "48 8B C4 48 89 50 ? 48 89 48 ? 55 53 56 57 41 54 41 55 41 56 41 57 48 8D A8 ? ? ? ? "
            "48 81 EC ? ? ? ? 0F 29 70";  // SCENESYSTEM.DLL
    }  // namespace signatures

    // NEU: Statische Offsets für Inventory
    namespace inventory {
        constexpr std::ptrdiff_t m_pCGCClient = 0xB8;  // GetCGCClient in CGCClientSystem
        constexpr std::ptrdiff_t m_pSOCache = 0x60;    // GetSOCache in CCSPlayerInventar
        constexpr std::ptrdiff_t m_pOwner = 0x10;      // GetOwner in CCSPlayerInventory
    }  // namespace inventory

    // NEU: Struktur-Offsets für Bone Calculation
    namespace skeleton {
        constexpr std::ptrdiff_t m_vecBones = 0x80;        // Array von Bone-Transformationen
        constexpr std::ptrdiff_t bone_size = 0x20;         // Größe pro Bone (4x4 Matrix)
        constexpr std::ptrdiff_t m_nBoneCount = 0x78;      // Anzahl der Knochen
    }  // namespace skeleton

    // NEU: Rendering / Scene Node Offsets
    namespace scene {
        constexpr std::ptrdiff_t m_pSceneSystem = 0xA0;    // Zeiger zum Scene System
        constexpr std::ptrdiff_t m_vecDrawList = 0x40;     // Liste der Objekte zum Zeichnen
    }  // namespace scene

    // NEU: Virtual Function Indizes
    namespace vtable {
        constexpr int Init_CGCClientSystem = 33;
        constexpr int EquipItemInLoadout_CCSInventoryManager = 66;
        constexpr int GetLocalInventory_CCSInventoryManager = 69;
    }  // namespace vtable

}  // namespace offsets