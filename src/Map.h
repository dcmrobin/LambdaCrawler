#pragma once
#include "HelperFunctions.h"

#define MAX_PARTITIONS 40

extern int mapWidth;
extern int mapHeight;
extern int tileSize;

extern int minimapOffset;

// The map is a collection of tiles
extern std::vector<std::vector<Tile>> mapTiles;
extern std::vector<Terminal> terminals;
extern std::vector<Partition> mapPartitions;
extern Terminal currentTerminal;
extern Partition map;

extern int currentLevel;

void GenerateMap();
void Split(Partition region, int axis /*0=random 1=horizontal 2=vertical*/);
void SpawnEntities();