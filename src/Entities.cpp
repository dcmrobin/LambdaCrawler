#include "Entities.h"

std::vector<Entity> entities = {};

void UpdateEntities() {
    // A* pathfinding algorithm
    for (Entity& entity : entities) {
        // Only pathfind (chase) if near the player and is visible to them
        if (IsNearPosition(player.x, player.y, entity.x, entity.y, entity.detectionRange * tileSize)) {
            if (IsVisibleFromPosition(player.x, player.y, entity.x, entity.y)) {
                // Clear the open and closed lists for the entity
                entity.openList.clear();
                entity.closedList.clear();

                // Also convert entity position to tile coordinates
                int entityTileX = entity.x / tileSize;
                int entityTileY = entity.y / tileSize;

                // First add current node to the open list
                PathNode startNode = {entityTileX, entityTileY, nullptr, 0, 0, 0, false};
                entity.openList.push_back(startNode);
                
                // Pick node with lowest fCost from the open list as current node
                PathNode lowestFCostNode = entity.openList[0];
                for (int i = 0; i < (int)entity.openList.size(); i++) {
                    if (entity.openList[i].fCost < lowestFCostNode.fCost) {
                        lowestFCostNode = entity.openList[i]; // Get the lowest fCost node from the open list
                    }
                }

                // Is current node target node? If so, the path has been found, as the entity is already there
                if (lowestFCostNode.x == player.x / tileSize && lowestFCostNode.y == player.y / tileSize) {
                    // Move current node to path and break out of the loop
                    entity.path.push_back(lowestFCostNode);
                    break;
                } else {
                    // Move current node from open list to closed list
                    entity.closedList.push_back(lowestFCostNode);
                }
                
                // For each neighbor of the current node, is the neighbor a wall or in a closed list?
                for (int x = -1; x <= 1; x++) {
                    for (int y = -1; y <= 1; y++) {
                        if (x == 0 && y == 0) continue; // Skip the current node itself
                        if (mapTiles[lowestFCostNode.y + y][lowestFCostNode.x + x].solid) continue; // Skip if neighbor is a wall
                        if (PathNodeInClosedList(lowestFCostNode, entity.closedList)) continue; // Skip if neighbor is in closed list
                    }
                }
            }
        }
    }
}