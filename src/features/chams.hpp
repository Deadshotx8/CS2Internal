#pragma once
#include "../sdk/scene_system.hpp"

namespace chams {
    // ============================================
    // PUBLIC API
    // ============================================

    /// Render chams (colored player models)
    /// Called from the DrawAggregateSceneObjectArray hook
    void render(void* pAnimatableSceneObjectDesc, sdk::scene::C_AggregateSceneObject* object_array);

}  // namespace chams