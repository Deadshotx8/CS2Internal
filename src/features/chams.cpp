#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "chams.hpp"
#include "../core/globals.hpp"
#include "../sdk/entity.hpp"
#include "../sdk/entitylist.hpp"

namespace chams {
    namespace detail {
        // ============================================
        // INTERNAL: Implementation Details
        // ============================================

        // Hilfsfunktion zum Lesen des Speichers
        template <typename T>
        bool SafeRead(uintptr_t address, T& out) {
            if (address < 0x100000 || address > 0x7FFFFFFEFFFF)
                return false;
            __try {
                out = *reinterpret_cast<T*>(address);
                return true;
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                return false;
            }
        }

        void render_impl(void* pAnimatableSceneObjectDesc,
                         sdk::scene::C_AggregateSceneObject* object_array) {
            if (!object_array || !object_array->m_pData)
                return;
            if (!globals::IsChamsEnabled())
                return;

            // 1. Objekt in unsere Struktur umwandeln, um den Besitzer zu finden
            auto animatable_object =
                reinterpret_cast<sdk::scene::c_scene_animatable_object*>(pAnimatableSceneObjectDesc);
            if (!animatable_object)
                return;

            // 2. Index des Besitzers auslesen (welcher Spieler ist das?)
            uint32_t owner_index = animatable_object->owner_handle.get_entry_index();
            if (owner_index == 0)
                return;  // Gehört niemandem (z.B. der Map selbst)

            // EntityList pro Frame instanziieren und Pawn holen
            CEntityList entityList(globals::GetEntityList());
            uintptr_t pawn = entityList.GetPawnFromIndex(owner_index);
            if (!pawn)
                return;

            // 5. Spielerklasse initialisieren und Team überprüfen
            C_CSPlayerPawn player(pawn);
            if (!player.IsValid())
                return;

            int team = player.GetTeam();

            // 6. Nur einfärben, wenn es Team 2 (Terrorist) oder 3 (Counter-Terrorist) ist
            if (team != 2 && team != 3)
                return;

            // 7. Ist es ein Spieler im EIGENEN Team? Dann Originalfarbe behalten!
            if (team == globals::GetLocalTeam())
                return;

            // --- WENN WIR HIER SIND, IST ES SICHER EIN GEGNER! ---

            // Schleife durch alle Teilobjekte, die gerade gezeichnet werden
            for (int i = 0; i < object_array->m_nCount; ++i) {
                object_array->m_pData[i].r = 255;
                object_array->m_pData[i].g = 0;
                object_array->m_pData[i].b = 255;
            }
        }

    }  // namespace detail

    // ============================================
    // PUBLIC API
    // ============================================

    void render(void* pAnimatableSceneObjectDesc,
                sdk::scene::C_AggregateSceneObject* object_array) {
        detail::render_impl(pAnimatableSceneObjectDesc, object_array);
    }

}  // namespace chams