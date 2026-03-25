#pragma once

// ============================================
// ZENTRALE CHEAT-ENGINE API
// ============================================
// Dies ist die EINZIGE öffentliche Schnittstelle
// die externe Module verwenden sollen
// ============================================

namespace CheatEngine {
    /// Initialize the cheat engine
    /// Must be called once before any other operations
    bool Initialize();

    /// Update the cheat engine state
    /// Call this every frame
    void Update();

    /// Shutdown the cheat engine
    /// Call this before unloading
    void Shutdown();

    // ==========================================
    // Feature Controls (Safe Public API)
    // ==========================================

    /// Enable/Disable ESP rendering
    void SetESPEnabled(bool enabled);
    bool IsESPEnabled();

    /// Enable/Disable Chams rendering
    void SetChamsEnabled(bool enabled);
    bool IsChamsEnabled();

    /// Enable/Disable menu
    void SetMenuOpened(bool opened);
    bool IsMenuOpened();

    /// Get local player team
    int GetLocalTeam();
    void SetLocalTeam(int team);

}  // namespace CheatEngine
