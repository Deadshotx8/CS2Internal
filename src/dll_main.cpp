#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <stdexcept>
#include <fstream>
#include <string>

#include "public/CheatEngine.hpp"
#include "core/logger.hpp"

// Globale Log-Funktion für die dll_main
void LogMain(const std::string& message) {
    std::ofstream log_file("cs2_cheat_log.txt", std::ios::app);
    if (log_file.is_open()) {
        log_file << message << std::endl;
        log_file.close();
    }
}

DWORD WINAPI cheat_thread(LPVOID instance) {
    LogMain("======================================");
    LogMain("[START] Cheat Thread wurde gestartet!");
    logger::Log("Cheat initialized - starting ESP logging");

    try {
        LogMain("[INFO] Starte CheatEngine::Initialize()...");
        if (!CheatEngine::Initialize()) {
            throw std::runtime_error("CheatEngine::Initialize() returned false");
        }
        LogMain("[OK] CheatEngine::Initialize() erfolgreich!");
        logger::Log("CheatEngine initialized successfully");
    } catch (const std::exception& e) {
        LogMain(std::string("[FEHLER] Exception gefangen: ") + e.what());
        logger::Log(std::string("EXCEPTION: ") + e.what());
        CheatEngine::Shutdown();
        MessageBoxA(nullptr, e.what(), "Error", MB_ICONERROR);
        FreeLibraryAndExitThread(reinterpret_cast<HMODULE>(instance), 1);
    } catch (...) {
        // Fängt andere, nicht-standardmäßige Fehler ab
        LogMain("[FATALER FEHLER] Unbekannter Crash im Thread!");
        logger::Log("FATAL ERROR: Unknown exception in thread");
        CheatEngine::Shutdown();
    }

    while (!(GetAsyncKeyState(VK_END) & 1)) {
        CheatEngine::Update();
        Sleep(100);
    }

    LogMain("[INFO] Cheat wird beendet (END-Taste gedrückt).");

    CheatEngine::Shutdown();

    MessageBoxA(nullptr, "Cheat wird beendet...", "Info", MB_ICONINFORMATION);
    FreeLibraryAndExitThread(reinterpret_cast<HMODULE>(instance), 0);
    return 0;
}

DWORD APIENTRY DllMain(HINSTANCE instance, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(instance);
        HANDLE thread = CreateThread(nullptr, 0, cheat_thread, instance, 0, nullptr);
        if (thread) {
            CloseHandle(thread);
        }
    }
    return TRUE;
}