#pragma once
#include "HelperFunctions.h"

struct Entity {
    std::string name = "pi";
    std::string spriteName = "pi_idle";
    int x = 0;
    int y = 0;
    int speed = 5;
    int damage = 10;
    int maxHealth = 100;
    int currentHealth = 100;
    Hitbox hitbox = {0, 0, 16, 16};
    std::vector<PathNode> path = {};
};

extern std::vector<Entity> entities;

void UpdateEntities();