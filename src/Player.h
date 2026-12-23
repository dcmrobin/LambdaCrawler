#pragma once
#include "HelperFunctions.h"

struct Player {
    int x = 40;
    int y = 40;
    int dx = 0;
    int dy = 1;
    int prevDX = 0;
    int prevDY = 1;
    bool moving = false;
    std::string spriteName = "player_idle";
    int speed = 1;
    int maxHealth = 100;
    int currentHealth = 100;
    int currentPower = 5;
    float xReload = 1;
    float intReload = 1;
    Hitbox hitbox = {3, 28, 10, 4};
    // Returns the hitbox in world coordinates
    Hitbox getWorldHitbox() const {
        return Hitbox{x + hitbox.x, y + hitbox.y, hitbox.width, hitbox.height};
    }
};

extern Player player;

extern Tile currentIntersectingTile;

void HandlePlayerInput();
Terminal GetTerminal(int x, int y);