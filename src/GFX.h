#pragma once
#include "HelperFunctions.h"

extern int cameraX;
extern int cameraY;
extern SDL_Renderer* renderer;
extern SDL_Window* window;

// Sprite map
extern std::unordered_map<std::string, SDL_Texture*> sprites;

// Font map
extern std::unordered_map<std::string, TTF_Font*> fonts;

// Sprite names
extern std::vector<std::string> sprite_names;
extern SDL_Point cursor_hotspot;

// Init & cleanup
void Init(SDL_Renderer* renderer);
void Cleanup();

// Sprite loading & drawing
void LoadSprite(const std::string& name, const char* path);
void DrawSprite(const std::string& name, int x, int y, int w = 16, int h = 16, float brightness = 1.0f);

// Mouse pointer
void SetCustomCursor(const std::string& sprite_name, int hot_x = 0, int hot_y = 0);
void ShowSystemCursor(bool show);
void DrawCustomCursor();

// Font loading & text drawing
void LoadFont(const std::string& name, const char* path, int size);
void DrawText(const std::string& font_name, const std::string& text, int x, int y, SDL_Color color, float scale, TextAlignment alignment);
struct ColoredTextSpan {
    std::string text;
    SDL_Color color;
};
void DrawColoredText(const std::string& font_name, const std::vector<ColoredTextSpan>& spans, int x, int y, float scale, TextAlignment alignment);
void DrawTextBox(const std::string& font_name, const std::string& text, int x, int y, int box_width, int box_height, SDL_Color color, float scale, TextAlignment alignment);

// Shapes
void DrawRect(int x, int y, int w, int h, SDL_Color color);
void FillRect(int x, int y, int w, int h, SDL_Color color);
void DrawLine(int x1, int y1, int x2, int y2, SDL_Color color);
void DrawCircle(int cx, int cy, int radius, SDL_Color color);
void FillCircle(int cx, int cy, int radius, SDL_Color color);
void FillPolygon(const SDL_Point* points, int count, SDL_Color color);