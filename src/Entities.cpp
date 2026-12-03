#include "Entities.h"

std::vector<Entity> entities = {};

bool PathNodeInList(PathNode node, std::vector<PathNode> list) {
    for (auto& listNode : list) {
        if (node.x == listNode.x && node.y == listNode.y) {
            return true;
        }
    }
    return false;
}

PathNode GetNodeInList(PathNode node, std::vector<PathNode> list) {
    for (auto& listNode : list) {
        if (node.x == listNode.x && node.y == listNode.y) {
            return listNode;
        }
    }
    return {0, 0, 0, 0, 0, 0, 0, false}; // Return a default PathNode if not found
}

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
                PathNode startNode = {entityTileX, entityTileY, 0, 0, 0, 0, 0, false};
                entity.openList.push_back(startNode);

                while (!entity.openList.empty()) {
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
                    if (lowestFCostNode.x == player.x / tileSize && lowestFCostNode.y == player.y / tileSize) {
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

                            PathNode neighborNode = {lowestFCostNode.x + x, lowestFCostNode.y + y, lowestFCostNode.x, lowestFCostNode.y, 0, 0, 0, false};
                            if (mapTiles[lowestFCostNode.y + y][lowestFCostNode.x + x].solid) continue; // Skip if neighbor is a wall
                            if (PathNodeInList(neighborNode, entity.closedList)) continue; // Skip if neighbor is in closed list

                            // Calculate the G cost of the neighbor node
                            int gCost = lowestFCostNode.gCost + 1;
                            // Calculate the H cost of the neighbor node (Simply an integer distance from the neighbor node to the target node)
                            int hCost = abs((lowestFCostNode.x + x) - (player.x / tileSize)) + abs((lowestFCostNode.y + y) - (player.y / tileSize));
                            // Calculate the F cost of the neighbor node
                            int fCost = gCost + hCost;
                            // Is this neighbor already in the open list but with a lower F cost? Skip it if so
                            if (PathNodeInList(neighborNode, entity.openList)) {
                                PathNode existingNode = GetNodeInList(neighborNode, entity.openList);
                                if (existingNode.fCost <= fCost) {                                          // UH OH, even if we found a cheaper path, but the neighbor already exists in the open list, it skips it! It should update it instead.
                                    continue;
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
        }
    }
}