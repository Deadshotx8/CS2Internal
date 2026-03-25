#include "../public/CheatEngine.hpp"

#include "../core/interfaces.hpp"
#include "../core/hooks.hpp"
#include "../core/menu.hpp"
#include "../core/globals.hpp"
#include "../sdk/memory_utils.hpp"
#include "../sdk/offsets.hpp"
#include "../core/logger.hpp"

namespace CheatEngine {

bool Initialize() {
    try {
        // 1. Interfaces initialisieren
        interfaces::create();

        // 2. Hooks erstellen (muss nach Interfaces erfolgen)
        hooks::create();

        // 3. Menu (ImGui) initialisieren
        menu::create();

        // 4. EntityList Pattern-Scan und Setzen
        {
            std::uint8_t* pattern_addr = sdk::find_pattern("client.dll", offsets::signatures::EntityList);
            if (!pattern_addr) {
                logger::Log("[ERROR] EntityList pattern not found!");
                offsets::SetEntityList(0);
            } else {
                // Pattern: 48 8B 05 ? ? ? ? -> mov rax, [rip+xxxxxx]
                // Offset ist an 3. Byte (pattern_addr+3), 4 Bytes little endian
                std::int32_t rel_offset = *reinterpret_cast<std::int32_t*>(pattern_addr + 3);
                std::uintptr_t abs_addr = reinterpret_cast<std::uintptr_t>(pattern_addr + 7 + rel_offset);
                offsets::SetEntityList(abs_addr);
                logger::Log("[OK] EntityList pattern found and set: 0x" + std::to_string(abs_addr));
            }
        }

        return true;
    } catch (...) {
        return false;
    }
}

    void Update() {
        // Diese Funktion wird später erweitert, wenn wir mehr Logik brauchen
        // Vorläufig wird alles über die Hooks gelöst
    }

    void Shutdown() {
        try {
            menu::destroy();
            hooks::destroy();
            interfaces::destroy();
        } catch (...) {
            // Fehler beim Shutdown ignorieren
        }
    }

    // ==========================================
    // Feature Controls
    // ==========================================

    void SetESPEnabled(bool enabled) {
        globals::SetESPEnabled(enabled);
    }

    bool IsESPEnabled() {
        return globals::IsESPEnabled();
    }

    void SetChamsEnabled(bool enabled) {
        globals::SetChamsEnabled(enabled);
    }

    bool IsChamsEnabled() {
        return globals::IsChamsEnabled();
    }

    void SetMenuOpened(bool opened) {
        globals::SetMenuOpened(opened);
    }

    bool IsMenuOpened() {
        return globals::IsMenuOpened();
    }

    int GetLocalTeam() {
        return globals::GetLocalTeam();
    }

    void SetLocalTeam(int team) {
        globals::SetLocalTeam(team);
    }

}  // namespace CheatEngine
