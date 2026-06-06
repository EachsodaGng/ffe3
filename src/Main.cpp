#include <Windows.h>
#include <thread>
#include "ESP.h"

// Global ESP instance
ESP* g_ESP = nullptr;
bool g_Running = true;

// Main loop - runs in separate thread
void MainLoop() {
    if (!g_ESP->Initialize()) {
        MessageBoxA(nullptr, "Failed to initialize ESP", "Error", MB_OK);
        return;
    }

    while (g_Running) {
        // Update player positions
        g_ESP->UpdatePlayers();

        // Draw ESP boxes
        g_ESP->DrawESPBoxes();

        // Small delay to avoid excessive CPU usage
        Sleep(10);
    }
}

// DLL Entry Point
BOOL APIENTRY DllMain(HMODULE hModule, DWORD dwReason, LPVOID lpReserved) {
    switch (dwReason) {
        case DLL_PROCESS_ATTACH:
            DisableThreadLibraryCalls(hModule);
            
            // Create ESP instance
            g_ESP = new ESP();
            
            // Start main loop in separate thread
            std::thread mainThread(MainLoop);
            mainThread.detach();
            
            break;

        case DLL_PROCESS_DETACH:
            g_Running = false;
            
            if (g_ESP) {
                delete g_ESP;
                g_ESP = nullptr;
            }
            
            break;
    }

    return TRUE;
}

// Export function to manually trigger ESP update (optional)
extern "C" {
    __declspec(dllexport) void UpdateESP() {
        if (g_ESP) {
            g_ESP->UpdatePlayers();
            g_ESP->DrawESPBoxes();
        }
    }

    __declspec(dllexport) int GetPlayerCount() {
        if (g_ESP) {
            return g_ESP->GetPlayers().size();
        }
        return 0;
    }
}
