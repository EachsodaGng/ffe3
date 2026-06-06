#pragma once
#include <vector>
#include <cstdint>
#include "Vector3.h"

struct Player {
    uint64_t id;
    char name[64];
    float x, y, z;          // World coordinates
    float health;
    bool alive;
    bool isEnemy;
    int screenX, screenY;   // Screen coordinates for ESP box
    int boxWidth, boxHeight; // Box dimensions
};

class ESP {
public:
    ESP();
    ~ESP();

    // Initialize ESP module
    bool Initialize();

    // Update player list from game memory
    void UpdatePlayers();

    // Draw ESP boxes for all players
    void DrawESPBoxes();

    // Get all detected players
    const std::vector<Player>& GetPlayers() const;

    // Clear player list
    void ClearPlayers();

private:
    std::vector<Player> players;

    // Helper functions
    bool ReadPlayerData(uintptr_t baseAddress, Player& outPlayer);
    bool WorldToScreen(float worldX, float worldY, float worldZ, int& screenX, int& screenY);
    void DrawBox(int x, int y, int width, int height, bool isEnemy);
};
