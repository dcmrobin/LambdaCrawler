#include "Entities.h"

std::vector<Entity> entities = {};
std::vector<Projectile> projectiles = {};

bool PathNodeInList(PathNode node, const std::vector<PathNode>& list) {
    for (auto& listNode : list) {
        if (node.x == listNode.x && node.y == listNode.y) {
            return true;
        }
    }
    return false;
}

PathNode GetNodeInList(PathNode node, const std::vector<PathNode>& list) {
    for (auto& listNode : list) {
        if (node.x == listNode.x && node.y == listNode.y) {
            return listNode;
        }
    }
    return {0, 0, 0, 0, 0, 0, 0, false}; // Return a default PathNode if not found
}

void UpdateEntities() {
    // A* pathfinding algorithm and movement for each entity
    for (Entity& entity : entities) {
        if (entity.currentHealth <= 0) {
            continue; // Entity is dead
        }
        // Only pathfind (chase) if near the player and is visible to them
        int playerTileX = (player.x + player.hitbox.x + player.hitbox.width / 2) / tileSize;
        int playerTileY = (player.y + player.hitbox.y + player.hitbox.height / 2) / tileSize;
        if (entity.name != "3" && entity.name != "minus_1" && entity.name != "1" && IsNearPosition(playerTileX, playerTileY, entity.x / tileSize, entity.y / tileSize, entity.detectionRange)) { // If near player
            if (IsVisibleFromPosition(playerTileX, playerTileY, entity.x / tileSize, entity.y / tileSize)) { // If visible to player
                if (entity.path.empty() || playerTileX != entity.pathTargetX || playerTileY != entity.pathTargetY) {
                    entity.pathTargetX = playerTileX;
                    entity.pathTargetY = playerTileY;
                    entity.path.clear();
                    // Clear the open and closed lists for the entity
                    entity.openList.clear();
                    entity.closedList.clear();

                    // Also convert entity position to tile coordinates
                    int entityTileX = entity.x / tileSize;
                    int entityTileY = entity.y / tileSize;

                    // First add current node to the open list
                    PathNode startNode = {entityTileX, entityTileY, 0, 0, 0, 0, 0, false};
                    entity.openList.push_back(startNode);

                    int expireTimer = 0; // Timer to prevent infinite loops

                    while (!entity.openList.empty() && expireTimer <= 2000) {
                        expireTimer++; // Increment the expire timer to prevent infinite loops
                        // Pick node with lowest fCost from the open list as current node
                        PathNode lowestFCostNode = entity.openList[0];
                        int lowestFCostIndex = 0;
                        for (int i = 0; i < (int)entity.openList.size(); i++) {
                            if (entity.openList[i].fCost < lowestFCostNode.fCost) {
                                lowestFCostNode = entity.openList[i]; // Get the lowest fCost node from the open list
                                lowestFCostIndex = i; // Get the index of the lowest fCost node from the open list
                            }
                        }

                        // Is current node target node? If so, the path has been found, as the entity is already there
                        if (lowestFCostNode.x == playerTileX && lowestFCostNode.y == playerTileY) {
                            // Path has been found! Construct the path.
                            entity.path.clear();
                            PathNode currentNode = lowestFCostNode;
                            while (currentNode.x != entityTileX || currentNode.y != entityTileY) {
                                entity.path.push_back(currentNode);
                                currentNode = GetNodeInList({currentNode.parentX, currentNode.parentY, 0, 0, 0, 0, 0, false}, entity.closedList);
                            }
                            std::reverse(entity.path.begin(), entity.path.end()); // Reverse the path so that it goes from the entity to the player
                            break;
                        } else {
                            // Move current node from open list to closed list
                            entity.closedList.push_back(lowestFCostNode);
                            entity.openList.erase(entity.openList.begin() + lowestFCostIndex);
                        }
                        
                        // For each neighbor of the current node, is the neighbor a wall or in a closed list?
                        for (int x = -1; x <= 1; x++) {
                            for (int y = -1; y <= 1; y++) {
                                if (x == 0 && y == 0) continue; // Skip the current node itself
                                if (lowestFCostNode.x + x < 0 || lowestFCostNode.x + x >= mapWidth
                                    || lowestFCostNode.y + y < 0 || lowestFCostNode.y + y >= mapHeight) continue; // Skip if neighbor is out of bounds

                                PathNode neighborNode = {lowestFCostNode.x + x, lowestFCostNode.y + y, lowestFCostNode.x, lowestFCostNode.y, 0, 0, 0, false};
                                if (mapTiles[lowestFCostNode.x + x][lowestFCostNode.y + y].solid) continue; // Skip if neighbor is a wall
                                if (PathNodeInList(neighborNode, entity.closedList)) continue; // Skip if neighbor is in closed list

                                // Calculate the G cost of the neighbor node
                                int gCost = lowestFCostNode.gCost + 1;
                                // Calculate the H cost of the neighbor node (Simply an integer distance from the neighbor node to the target node)
                                int hCost = std::max(abs((lowestFCostNode.x + x) - playerTileX), abs((lowestFCostNode.y + y) - playerTileY));
                                // Calculate the F cost of the neighbor node
                                int fCost = gCost + hCost;
                                // Is this neighbor already in the open list but with a lower F cost? Skip it if so
                                if (PathNodeInList(neighborNode, entity.openList)) {
                                    PathNode existingNode = GetNodeInList(neighborNode, entity.openList);
                                    if (existingNode.fCost <= fCost) {
                                        continue;
                                    } else {
                                        // Update the existing node in the open list with the new costs and parent
                                        for (auto& listNode : entity.openList) {
                                            if (listNode.x == neighborNode.x && listNode.y == neighborNode.y) {
                                                listNode.gCost = gCost;
                                                listNode.hCost = hCost;
                                                listNode.fCost = fCost;
                                                listNode.parentX = lowestFCostNode.x;
                                                listNode.parentY = lowestFCostNode.y;
                                                break;
                                            }
                                        }
                                        continue; // Skip adding the neighbor node to the open list since it already exists with a lower F cost
                                    }
                                }

                                // Add the neighbor node to the open list
                                neighborNode.gCost = gCost;
                                neighborNode.hCost = hCost;
                                neighborNode.fCost = fCost;
                                neighborNode.parentX = lowestFCostNode.x;
                                neighborNode.parentY = lowestFCostNode.y;
                                entity.openList.push_back(neighborNode);
                            }
                        }
                    }
                }

                // Move the entity along the path if it exists
                if (!entity.path.empty()) {
                    PathNode nextNode = entity.path[0];
                    int nextNodeX = nextNode.x * tileSize;
                    int nextNodeY = nextNode.y * tileSize;
                    // Move the entity towards the next node in the path
                    if (entity.x < nextNodeX) {
                        entity.x += entity.speed;
                        if (entity.x > nextNodeX) entity.x = nextNodeX; // Prevent overshooting
                    } else if (entity.x > nextNodeX) {
                        entity.x -= entity.speed;
                        if (entity.x < nextNodeX) entity.x = nextNodeX; // Prevent overshooting
                    }
                    if (entity.y < nextNodeY) {
                        entity.y += entity.speed;
                        if (entity.y > nextNodeY) entity.y = nextNodeY; // Prevent overshooting
                    } else if (entity.y > nextNodeY) {
                        entity.y -= entity.speed;
                        if (entity.y < nextNodeY) entity.y = nextNodeY; // Prevent overshooting
                    }

                    if (entity.x == nextNodeX && entity.y == nextNodeY) {
                        // Remove the node from the path once the entity reaches it
                        entity.path.erase(entity.path.begin());
                    }
                }
            }
        }

        Hitbox entityHitbox = {entity.x + entity.hitbox.x, entity.y + entity.hitbox.y, entity.hitbox.width, entity.hitbox.height};

        // Check if colliding with player
        if ((entity.name == "pi" || entity.name == "i") && Intersects(entityHitbox, player.getWorldHitbox())) {
            entity.currentHealth = 0;
            player.currentHealth -= entity.damage;
            if (player.currentHealth <= 0) {
                gameState = STATE_DEAD;
            }
        }

        for (int i = 0; i < (int)projectiles.size(); i++) {
            Hitbox pHitbox = {projectiles[i].x + projectiles[i].hitbox.x, projectiles[i].y + projectiles[i].hitbox.y, projectiles[i].hitbox.width, projectiles[i].hitbox.height};
            if (Intersects(entityHitbox, pHitbox)) {
                switch (projectiles[i].type) {
                    case INT_CAST:
                        if (entity.name == "pi") {
                            entity.name = "3";
                            entity.spriteName = "3";
                        }
                        break;
                    case SQUARE:
                        if (entity.name == "i") {
                            entity.name = "minus_1";
                            entity.spriteName = "minus_1";
                        } else if (entity.name == "minus_1" || entity.name == "1") {
                            entity.name = "1";
                            entity.spriteName = "1";
                        } else {
                            entity.currentHealth -= 2;
                            Entity duplicate = entity;
                            entity.x += Random(-20, 20);
                            entity.y += Random(-20, 20);
                            entities.push_back(duplicate);
                        }
                        break;
                    default:
                        break;
                }
                projectiles[i].lifetime = 0;
            }
        }
    }
}

void UpdateProjectiles() {
    for (int i = 0; i < (int)projectiles.size(); i++) {
        if (projectiles[i].lifetime <= 0 ||
            projectiles[i].x >= mapWidth * tileSize || projectiles[i].y >= mapHeight * tileSize || projectiles[i].x <= 0 || projectiles[i].y <= 0) {
            projectiles.erase(projectiles.begin() + i);
        }
        if (mapTiles[std::round(projectiles[i].x / tileSize)][std::round(projectiles[i].y / tileSize)].type == WALL_TOP ||
            mapTiles[std::round(projectiles[i].x / tileSize)][std::round(projectiles[i].y / tileSize)].type == WALL) {
            projectiles[i].lifetime = 0;
        }
        projectiles[i].x += projectiles[i].dx * projectiles[i].speed;
        projectiles[i].y += projectiles[i].dy * projectiles[i].speed;
        projectiles[i].lifetime--;
    }
}