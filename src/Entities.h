#pragma once
#include "HelperFunctions.h"

struct Entity {
    std::string name = "pi";
    std::string spriteName = "pi_idle";
    int x = 0;
    int y = 0;
    int speed = 1;
    int damage = 10;
    int maxHealth = 100;
    int currentHealth = 100;
    int detectionRange = 10; // in tiles
    int giveUpTimer = 0;
    Hitbox hitbox = {0, 0, 16, 16};
    std::vector<PathNode> openList = {};
    std::vector<PathNode> closedList = {};
    std::vector<PathNode> path = {};
    int pathTargetX = -1;
    int pathTargetY = -1;
};

enum ProjectileType {
    INT_CAST,
    SQUARE,
};

struct Projectile {
    std::string spriteName = "player_projectile_int";
    ProjectileType type = INT_CAST;
    int x = 0;
    int y = 0;
    int dx = 0;
    int dy = 0;
    int speed = 3;
    int lifetime = 100;
    Hitbox hitbox = {0, 0, 16, 8};
};

extern std::vector<Entity> entities;
extern std::vector<Projectile> projectiles;

void UpdateEntities();
void UpdateProjectiles();