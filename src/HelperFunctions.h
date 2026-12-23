#pragma once
#include <SDL.h>
#include <algorithm>
#include <SDL_ttf.h>
#include <string>
#include <unordered_map>
#include <vector>
#include <SDL_image.h>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <random>
#include <fstream>
#include "Types.h"
#include "game.h"
#include "GFX.h"
#include "Player.h"
#include "Map.h"
#include "DisplayLogic.h"
#include "Entities.h"
#include "LambdaLogic.h"

extern float cameraXF;
extern float cameraYF;
extern const float CAMERA_LERP;
extern bool is_fullscreen;
extern int LOGICAL_WIDTH;
extern int LOGICAL_HEIGHT;
extern TTF_Font* font;

bool Intersects(Hitbox& current, Hitbox other);
void UpdateKeyStates();
void UpdateCamera();
void SeedRandom(const std::string& seed_string);
int Random(int min, int max);
bool CoinFlip();
bool IsKeyPressed(InputKey key, bool held);
void ChangeTile(int x, int y, bool solid, TileType type);
bool IsVisibleFromPosition(int startX, int startY, int targetX, int targetY);
bool IsNearPosition(int startX, int startY, int targetX, int targetY, int distance);
float CalculateBrightness(int mapX, int mapY, int playerX, int playerY, bool visited);
void UpdateButtons();
bool IsMouseButtonPressed(int button);
void TriggerButtonAction(ButtonAction action);
void UpdateSliders();
bool LoadGameIntoMemory();
void SaveGameToMemory();