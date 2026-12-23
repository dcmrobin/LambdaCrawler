#include "Player.h"

Player player = {};

Tile currentIntersectingTile = {ERR, {0, 0, 0, 0}, false, 0, 0};

extern int cameraX;
extern int cameraY;

void HandlePlayerInput() {
    if (player.xReload < 1) {
        player.xReload += 0.05;
        if (player.xReload >= 1) {
            player.xReload = 1;
        }
    }
    if (player.intReload < 1) {
        player.intReload += 0.05;
        if (player.intReload >= 1) {
            player.intReload = 1;
        }
    }
    // Handle movement
    auto canMove = [](int newX, int newY) {
        Hitbox newHitbox = player.getWorldHitbox();
        newHitbox.x = newX + player.hitbox.x;
        newHitbox.y = newY + player.hitbox.y;
        int startX = std::max(0, newHitbox.x / tileSize - 1);
        int endX = std::min(mapWidth - 1, (newHitbox.x + newHitbox.width) / tileSize + 1);
        int startY = std::max(0, newHitbox.y / tileSize - 1);
        int endY = std::min(mapHeight - 1, (newHitbox.y + newHitbox.height) / tileSize + 1);
        for (int x = startX; x < endX + 1; x++) {
            for (int y = startY; y < endY + 1; y++) {
                if (mapTiles[x][y].solid && Intersects(newHitbox, mapTiles[x][y].hitbox)) {
                    currentIntersectingTile = mapTiles[x][y];
                    return false;
                }
            }
        }
        return true;
    };

    // Handle player movement
    if (IsKeyPressed(KEY_UP, true)) {
        int newY = player.y - player.speed;
        player.dy = -1;
        player.prevDY = player.dy;
        player.prevDX = 0;
        player.moving = true;
        if (canMove(player.x, newY)) {
            player.y = newY;
        }
    }
    if (IsKeyPressed(KEY_DOWN, true)) {
        int newY = player.y + player.speed;
        player.dy = 1;
        player.prevDY = player.dy;
        player.prevDX = 0;
        player.moving = true;
        if (canMove(player.x, newY)) {
            player.y = newY;
        }
    }
    if (IsKeyPressed(KEY_LEFT, true)) {
        int newX = player.x - player.speed;
        player.dx = -1;
        player.dy = 0;
        player.prevDY = player.dy;
        player.prevDX = player.dx;
        player.moving = true;
        if (canMove(newX, player.y)) {
            player.x = newX;
        }
    }
    if (IsKeyPressed(KEY_RIGHT, true)) {
        int newX = player.x + player.speed;
        player.dx = 1;
        player.dy = 0;
        player.prevDY = player.dy;
        player.prevDX = player.dx;
        player.moving = true;
        if (canMove(newX, player.y)) {
            player.x = newX;
        }
    }
    if (IsKeyPressed(KEY_RIGHT, true) && IsKeyPressed(KEY_UP, true)) { player.dy = -1; player.dx = 1;player.prevDY = player.dy;player.prevDX = player.dx;}
    if (IsKeyPressed(KEY_RIGHT, true) && IsKeyPressed(KEY_DOWN, true)) { player.dy = 1; player.dx = 1;player.prevDY = player.dy;player.prevDX = player.dx;}
    if (IsKeyPressed(KEY_LEFT, true) && IsKeyPressed(KEY_UP, true)) { player.dy = -1; player.dx = -1;player.prevDY = player.dy;player.prevDX = player.dx;}
    if (IsKeyPressed(KEY_LEFT, true) && IsKeyPressed(KEY_DOWN, true)) { player.dy = 1; player.dx = -1;player.prevDY = player.dy;player.prevDX = player.dx;}
    if (!IsKeyPressed(KEY_UP, true) && !IsKeyPressed(KEY_DOWN, true) && !IsKeyPressed(KEY_LEFT, true) && !IsKeyPressed(KEY_RIGHT, true)) {
        player.moving = false;
        player.dx = 0;
        player.dy = 0;
    }

    if (IsKeyPressed(KEY_X, false) && player.intReload >= 1) {
        player.intReload = 0;
        Projectile projectile;
        projectile.type = INT_CAST;
        projectile.spriteName = "player_projectile_int";
        projectile.hitbox.width = 16;
        projectile.x = player.x;
        projectile.y = player.y + (player.hitbox.height/2)*10;
        projectile.dx = player.prevDX;
        projectile.dy = player.prevDY;
        projectiles.push_back(projectile);
    }
    if (IsKeyPressed(KEY_Z, false) && player.xReload >= 1) {
        player.xReload = 0;
        Projectile projectile;
        projectile.type = SQUARE;
        projectile.spriteName = "player_projectile_x_squared";
        projectile.hitbox.width = 8;
        projectile.x = player.x;
        projectile.y = player.y + (player.hitbox.height/2)*10;
        projectile.dx = player.prevDX;
        projectile.dy = player.prevDY;
        projectiles.push_back(projectile);
    }

    const int interactionRange = 24; // pixels
    for (int x = 0; x < mapWidth; x++) {
        for (int y = 0; y < mapHeight; y++) {
            // Calculate distance between player and tile
            int tileCenterX = mapTiles[x][y].x + mapTiles[x][y].width / 2;
            int tileCenterY = mapTiles[x][y].y + mapTiles[x][y].height / 2;
            int playerCenterX = player.x + player.hitbox.x + player.hitbox.width / 2;
            int playerCenterY = player.y + player.hitbox.y + player.hitbox.height / 2;
            int dx = tileCenterX - playerCenterX;
            int dy = tileCenterY - playerCenterY;
            int distanceSq = dx*dx + dy*dy;
            
            if (distanceSq <= interactionRange*interactionRange) {
                if (mapTiles[x][y].type == CHUTE_CLOSED || mapTiles[x][y].type == CHUTE_OPEN) {
                    DrawText(defaultFont, mapTiles[x][y].type == CHUTE_CLOSED ? "[X] Open chute" : "[X] Close chute", player.x - cameraX - 12, player.y - cameraY - 8, {255, 255, 255, 255}, 0.2f, ALIGN_CENTER);
                    if (mapTiles[x][y].type == CHUTE_OPEN) {
                        DrawText(defaultFont, "[Enter] Enter chute", player.x - cameraX - 12, player.y - cameraY - 3, {255, 255, 255, 255}, 0.2f, ALIGN_CENTER);
                        if (IsKeyPressed(KEY_ENTER, false)) {
                            // player has gone down the chute
                        }
                    }
                    if (IsKeyPressed(KEY_X, false)) {
                        // Toggle the chute state
                        TileType newType = (mapTiles[x][y].type == CHUTE_CLOSED) ? CHUTE_OPEN : CHUTE_CLOSED;
                        ChangeTile(mapTiles[x][y].x, mapTiles[x][y].y, false, newType);
                        break; // Only interact with one chute at a time
                    }
                } else if (mapTiles[x][y].type == TERMINAL) {
                    DrawText(defaultFont, "[X] Terminal", player.x - cameraX + 5, player.y - cameraY + 10, {255, 255, 255, 255}, 0.2f, ALIGN_CENTER);
                    if (IsKeyPressed(KEY_X, false)) {
                        gameState = STATE_TERMINAL;
                        currentTerminal = GetTerminal(x, y);
                    }
                }
            }
        }
    }
}

Terminal GetTerminal(int x, int y) {
    Tile targetTile = mapTiles[x][y];
    Terminal t;
    for (int i = 0; i < (int)terminals.size(); i++) {
        if (terminals[i].tile.x == targetTile.x && terminals[i].tile.y == targetTile.y) {
            t = terminals[i];
        }
    }
    return t;
}