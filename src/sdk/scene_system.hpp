#pragma once

#include <cstdint>

namespace sdk {
    namespace scene {

        class CMaterial2 {
        public:
            const char* GetName() {
                using fn = const char*(__fastcall*)(void*);
                return (*reinterpret_cast<fn**>(this))[0](this);
            }
        };

        struct Color_t {
            uint8_t r, g, b, a;
        };

        class c_base_handle {
        public:
            uint32_t m_index{};

            bool is_valid() const {
                return m_index != 0 && m_index != 0xFFFFFFFF;
            }
            int get_entry_index() const {
                return m_index & 0x7FFF;
            }
        };

        class c_game_scene_node {
        public:
            char pad_0000[0x10];
        };

        class c_material {
        public:
            const char* GetName() {
                using fn = const char*(__fastcall*)(void*);
                return (*reinterpret_cast<fn**>(this))[0](this);
            }
        };

        class c_scene_animatable_object {
        public:
            char pad_0000[0x10];
            void* mesh_instance{};
            void* desc{};
            char pad_0020[0x98];
            void* scene_world{};
            c_base_handle owner_handle{};
            char pad_00C4[0xC4];
            c_game_scene_node* skeleton{};
        };

        struct scene_data_clr_type {
            uint8_t r{}, g{}, b{}, a{};
        };

        class c_scene_data {
        public:
            char pad_0000[24];
            c_scene_animatable_object* scene_object{};
            c_material* material{};
            c_material* material_2{};
            char pad_0030[32];
            scene_data_clr_type clr{};
            char pad_0054[16];
        };

        class c_mesh_primitive_output_buffer {
        public:
            c_scene_data* m_out;
            int m_max_output_primitives;
            int m_start_primitive;
        };

        // Diese Klasse ist der Schlüssel für einfache Chams!
        class C_AggregateSceneObjectData {
        public:
            char pad_0000[0x38];

            uint8_t r;
            uint8_t g;
            uint8_t b;
            uint8_t a;  // wichtig (meist vorhanden!)

            char pad_003C[0x8];
        };

        // Das Hauptobjekt, das vom Spiel gerendert wird
        class C_AggregateSceneObject {
        private:
            char pad_0000[0x120];

        public:
            int m_nCount;  // Anzahl der zu zeichnenden Objekte
        private:
            char pad_0120[0x4];

        public:
            C_AggregateSceneObjectData* m_pData;  // Zeiger auf die Farb-Daten
        };

    }  // namespace scene
}  // namespace sdk