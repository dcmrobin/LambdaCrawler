#include "HelperFunctions.h"

KeyStates keystates;
GameStates gameState = STATE_MENU;
bool is_fullscreen = false;
// Camera state
float cameraXF = 0.0f;
float cameraYF = 0.0f;
const float CAMERA_LERP = 0.15f;
TTF_Font* font = TTF_OpenFont("assets/fonts/DiaryOfAn8BitMage-lYDD.ttf", 24);
static std::mt19937 map_gen(std::random_device{}());

void UpdateKeyStates() {
  // Save previous states
  keystates.upPressedPrev = keystates.upPressed;
  keystates.downPressedPrev = keystates.downPressed;
  keystates.zPressedPrev = keystates.zPressed;
  keystates.xPressedPrev = keystates.xPressed;
  keystates.leftPressedPrev = keystates.leftPressed;
  keystates.rightPressedPrev = keystates.rightPressed;
  keystates.startPressedPrev = keystates.startPressed;
  keystates.enterPressedPrev = keystates.enterPressed;
  keystates.escPressedPrev = keystates.escPressed;
  keystates.pPressedPrev = keystates.pPressed;

  // Read current states
  const Uint8* keystate = SDL_GetKeyboardState(NULL);
  keystates.upPressed = keystate[SDL_SCANCODE_UP] || keystate[SDL_SCANCODE_W];
  keystates.downPressed = keystate[SDL_SCANCODE_DOWN] || keystate[SDL_SCANCODE_S];
  keystates.leftPressed = keystate[SDL_SCANCODE_LEFT] || keystate[SDL_SCANCODE_A];
  keystates.rightPressed = keystate[SDL_SCANCODE_RIGHT] || keystate[SDL_SCANCODE_D];
  keystates.zPressed = keystate[SDL_SCANCODE_Z] || keystate[SDL_SCANCODE_LSHIFT];
  keystates.xPressed = keystate[SDL_SCANCODE_X] || keystate[SDL_SCANCODE_SPACE];
  keystates.startPressed = keystate[SDL_SCANCODE_ESCAPE];
  keystates.enterPressed = keystate[SDL_SCANCODE_RETURN];
  keystates.escPressed = keystate[SDL_SCANCODE_ESCAPE];
  keystates.pPressed = keystate[SDL_SCANCODE_P];
}

void UpdateCamera() {
    // Camera follows player smoothly if currentLevel > 0
    if (currentLevel > 0) {
        int targetX = player.x + player.hitbox.width / 2 - LOGICAL_WIDTH / 2;
        int targetY = player.y + player.hitbox.height * 7 - LOGICAL_HEIGHT / 2;
        // Clamp target
        targetX = std::max(0, std::min(targetX, (mapWidth * tileSize) - LOGICAL_WIDTH));
        targetY = std::max(0, std::min(targetY, (mapHeight * tileSize) - LOGICAL_HEIGHT));
        // Smoothly interpolate
        cameraXF += (targetX - cameraXF) * CAMERA_LERP;
        cameraYF += (targetY - cameraYF) * CAMERA_LERP;
        cameraX = static_cast<int>(cameraXF);
        cameraY = static_cast<int>(cameraYF);
    } else {
        cameraXF = cameraX = 0;
        cameraYF = cameraY = 0;
    }
}

void SeedRandom(const std::string& seed_string) {
    std::seed_seq seed_data(seed_string.begin(), seed_string.end());
    map_gen.seed(seed_data);
}

int Random(int min, int max) {
    if (min > max) std::swap(min, max); 
    
    std::uniform_int_distribution<int> rand_int(min, max);
    return rand_int(map_gen);
}

bool CoinFlip() {
    std::bernoulli_distribution coin_flip(0.5);
    return coin_flip(map_gen);
}

bool IsKeyPressed(InputKey key, bool held) {
    if (!held)
    {
        switch (key) {
            case KEY_UP:    return keystates.upPressed && !keystates.upPressedPrev;
            case KEY_DOWN:  return keystates.downPressed && !keystates.downPressedPrev;
            case KEY_LEFT:  return keystates.leftPressed && !keystates.leftPressedPrev;
            case KEY_RIGHT: return keystates.rightPressed && !keystates.rightPressedPrev;
            case KEY_Z:     return keystates.zPressed && !keystates.zPressedPrev;
            case KEY_X:     return keystates.xPressed && !keystates.xPressedPrev;
            case KEY_START: return keystates.startPressed && !keystates.startPressedPrev;
            case KEY_ENTER: return keystates.enterPressed && !keystates.enterPressedPrev;
            case KEY_ESC:   return keystates.escPressed && !keystates.escPressedPrev;
            case KEY_P:     return keystates.pPressed && !keystates.pPressedPrev;
            default:        return false;
        }
    }
    else
    {
        switch (key) {
            case KEY_UP:    return keystates.upPressed;
            case KEY_DOWN:  return keystates.downPressed;
            case KEY_LEFT:  return keystates.leftPressed;
            case KEY_RIGHT: return keystates.rightPressed;
            case KEY_Z:     return keystates.zPressed;
            case KEY_X:     return keystates.xPressed;
            case KEY_START: return keystates.startPressed;
            case KEY_ENTER: return keystates.enterPressed;
            case KEY_ESC:   return keystates.escPressed;
            case KEY_P:     return keystates.pPressed;
            default:        return false;
        }
    }
}

bool Intersects(Hitbox& current, Hitbox other){
    return (current.x < other.x + other.width &&
            current.x + current.width > other.x &&
            current.y < other.y + other.height &&
            current.y + current.height > other.y);
}

void ChangeTile(int x, int y, bool solid, TileType type) {
    mapTiles[x][y].solid = solid;
    mapTiles[x][y].type = type;
}

bool IsVisibleFromPosition(int startX, int startY, int targetX, int targetY) {
    const int dx = std::abs(targetX - startX);
    const int dy = std::abs(targetY - startY);
    const int stepX = startX < targetX ? 1 : -1;
    const int stepY = startY < targetY ? 1 : -1;
    int error = dx - dy;
    int x = startX;
    int y = startY;

    while (x != targetX || y != targetY) {
        const int doubledError = 2 * error;
        if (doubledError > -dy) {
            error -= dy;
            x += stepX;
        }
        if (doubledError < dx) {
            error += dx;
            y += stepY;
        }

        if (x == targetX && y == targetY) {
            return true;
        }

        const TileType type = mapTiles[x][y].type;
        if (type == WALL || type == WALL_TOP) {
            return false;
        }
    }

    return true;
}

bool IsNearPosition(int startX, int startY, int targetX, int targetY, int distance) {
    int dx = targetX - startX;
    int dy = targetY - startY;
    return (dx * dx + dy * dy) <= (distance * distance);
}

float CalculateBrightness(int mapX, int mapY, int playerX, int playerY, bool visited) {
    constexpr float maxBrightness = 1.0f;
    const float minBrightness = visited ? 0.2f : 0.0f;
    constexpr float falloffStart = 5.0f;
    constexpr float falloffEnd = 10.0f;

    const float distanceX = static_cast<float>(playerX - mapX);
    const float distanceY = static_cast<float>(playerY - mapY);
    const float distance = std::sqrt(distanceX * distanceX + distanceY * distanceY);
    if (distance >= falloffEnd) {
        return minBrightness;
    }

    int totalNeighbors = 0;
    int litNeighbors = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) {
                continue;
            }

            const int neighborX = mapX + dx;
            const int neighborY = mapY + dy;
            if (neighborX < 0 || neighborX >= mapWidth ||
                neighborY < 0 || neighborY >= mapHeight) {
                continue;
            }

            totalNeighbors++;
            if (IsVisibleFromPosition(playerX, playerY, neighborX, neighborY)) {
                litNeighbors++;
            }
        }
    }

    const float litFraction = totalNeighbors > 0
        ? static_cast<float>(litNeighbors) / totalNeighbors
        : 0.0f;
    float brightness = minBrightness + litFraction * (maxBrightness - minBrightness);

    if (distance > falloffStart) {
        const float falloffRange = falloffEnd - falloffStart;
        const float factor = std::clamp(1.0f - (distance - falloffStart) / falloffRange, 0.0f, 1.0f);
        brightness = minBrightness + factor * (brightness - minBrightness);
    }

    return std::clamp(brightness, minBrightness, maxBrightness);
}

void UpdateButtons() {
    int mouseX, mouseY;
    SDL_GetMouseState(&mouseX, &mouseY);
    for (auto& button : buttons) {
        if (button.text == "null") continue; // Skip buttons that aren't initialized

        if (!button.active) { // Only update this button if it is active
            button.spriteName = "button_pressed"; // Change the buttons sprite to "greyed-out" (the pressed sprite) and skip it
            continue;
        }

        // Check if another button is already pressed, and if so, don't update this one
        bool aButtonIsAlreadyPressed = false;
        for (auto& b : buttons) {
            if (b.pressed) {
                aButtonIsAlreadyPressed = true;
            }
        }
        if (aButtonIsAlreadyPressed && IsMouseButtonPressed(1)) {
            continue;
        }

        // Check if a slider is being cahnged, and if so, don't update this button
        bool aSliderIsAlreadyBeingChanged = false;
        for (auto& s : sliders) {
            if (s.handleGrabbed) {
                aSliderIsAlreadyBeingChanged = true;
            }
        }
        if (aSliderIsAlreadyBeingChanged && IsMouseButtonPressed(1)) {
            continue;
        }

        // Convert global mouse position to viewport mouse position
        float logical_x, logical_y;
        SDL_RenderWindowToLogical(renderer, mouseX, mouseY, &logical_x, &logical_y);
        // Check if the mouse pointer position is inside the bounds of the button (this line was too long to fit on the screen all at once)
        button.highlighted = ((int)(logical_x - cursor_hotspot.x-5) >= button.x && (int)(logical_x - cursor_hotspot.x+5) <= button.x + button.width &&
                          (int)(logical_y - cursor_hotspot.y-5) >= button.y && (int)(logical_y - cursor_hotspot.y+5) <= button.y + button.height);
        
        // Change button pressed flags according to left mouse button presses depending on if the button is highlighted over in the first place
        if (button.highlighted && IsMouseButtonPressed(1)) {
            button.pressed = true;
        } else if (button.pressed && !IsMouseButtonPressed(1) && button.highlighted) {
            button.pressed = false;
            TriggerButtonAction(button.action); // Trigger the button's action
        } else {
            button.pressed = false;
        }
        // Change button sprites to highlighted/pressed/idle according to its highlighted/pressed flags
        if (!button.pressed && !button.highlighted) {
            button.spriteName = button.originalSpriteName;
        } else if (button.highlighted && !button.pressed) {
            button.spriteName = button.originalSpriteName + "_highlighted";
        } else if (button.pressed) {
            button.spriteName = button.originalSpriteName + "_pressed";
        }
    }
}

bool IsMouseButtonPressed(int button) {
    Uint32 mouseState = SDL_GetMouseState(NULL, NULL);
    return (mouseState & SDL_BUTTON(button)) != 0;
}

void TriggerButtonAction(ButtonAction action) {
    switch (action) { // Look through the ButtonAction enum to find the one that was referenced in the function call
        case BTN_QUIT_APPLICATION:
            std::exit(0); // Cleanly exit the application
            break;
        case BTN_SHOW_STATEMENT:
            if (buttons[1].text != "Game Loaded") {
                GenerateRoot();
                player.currentHealth = player.maxHealth;
                player.currentPower = MinSteps(rootNode);
                gameState = STATE_SHOW_STATEMENT; // Change the gameState to show the statement that needs to be simplified in this run
            } else {
                if (currentLevel <= 0) currentLevel = 1;
                gameState = STATE_RUN;
                for (auto &button : buttons) {
                    button.text = "null";
                }
            }
            break;
        case BTN_START_GAME:
            for (auto &button : buttons) {
                button.text = "null"; // Loop through all of the buttons and disable them, as they are not present in the initial game view
            }
            gameState = STATE_RUN; // Change the gameState to playing the game so that rendering logic changes from rendering the menu to rendering the game
            GenerateMap();
            SpawnEntities();
            currentLevel = 1;
            break;
        case BTN_LOAD_GAME:
            if (std::filesystem::exists("save.dat")) { // Check if the save file exists
                if (LoadGameIntoMemory()) {
                    buttons[1].text = "Game Loaded"; // Show confirmation that the save file has been loaded
                } else {
                    buttons[1].text = "Save Unreadable";
                }
            } else {
                buttons[1].text = "No Save File"; // Show to the player that no save file exists
            }
            buttons[1].active = false; // Load game button disables no matter the outcome so that the player doesn't press it more than necessary
            break;
        case BTN_SAVE_GAME:
            SaveGameToMemory();
        case BTN_SHOW_SETTINGS:
            showSettings = true; // Set the showSettings flag to true in order to tell RenderMenu() to draw the settings panel
            settingsApplied = false; // Reset the settingsApplied flag to false, as the player has just opened the settings panel and hasn't applied any changes yet
            originalVolumeSliderValue = sliders[0].value; // Store the original volume slider value so that it can be reverted
            buttons[9].active = false; // Grey out the apply button, as the player hasn't changed any settings yet
            for (int i = 0; i < 4; i++) {
                buttons[i].active = false; // Loop through the four first buttons (the four on the title screen) and deactivate them - they are not part of the settings panel
            }
            // Set the names of all the settings panel's buttons once (all the buttons that use sprites- in this case, just the exit button)
            buttons[4].spriteName = "exitButton";
            buttons[4].originalSpriteName = "exitButton";
            break;
        case BTN_HIDE_SETTINGS:
            showSettings = false; // Set the showSettings flag to false in order to tell RenderMenu() to stop drawing the settings panel
            if (!settingsApplied) {
                sliders[0].value = originalVolumeSliderValue; // Revert the volume slider to its original value if the player exits the settings panel without applying any changes
            }
            for (int i = 4; i < (int)buttons.size(); i++) {
                buttons[i].text = "null"; // Loop through all of the buttons on the settings panel and set them to null so that they won't be drawn, as the panel has been closed
            }
            for (int i = 0; i < 4; i++) {
                if (buttons[i].text == "No Save File" || buttons[i].text == "Game Loaded") {continue;} // Don't reactivate load game button if it was already pressed
                buttons[i].active = true; // Loop through the four first buttons (the four on the title screen) and reactivate them
            }
            break;
        case BTN_FULLSCREEN:
            SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP); // Set the window to fullscreen mode
            is_fullscreen = true;
            break;
        case BTN_WINDOWED:
            SDL_SetWindowFullscreen(window, 0); // Set the window to windowed mode
            is_fullscreen = false;
            break;
        case BTN_LOAD_SETTINGS:
            if (buttons[7].text != "Corrupt") {
                if (std::filesystem::exists("settings.dat")) {
                    // Load settings from the file and set them in the settings panel
                    SDL_RWops* file = SDL_RWFromFile("settings.dat", "rb");
                    char buffer[32] = {0}; // Buffer to hold contents of settings.dat
                    size_t bytesRead = SDL_RWread(file, buffer, sizeof(char), sizeof(buffer) - 1);
                    SDL_RWclose(file);
                    // Ensure file contains only numbers and first character is not a space or a 0:
                    bool containsInvalidData = false;
                    for (size_t i = 0; i < bytesRead; ++i) {
                        if (!isdigit(buffer[i]) || (i == 0 && (buffer[i] == ' ' || buffer[i] == '0'))) {
                            containsInvalidData = true;
                            break;
                        }
                    }
                    int newVol = SDL_atoi(buffer); // Convert the buffer to an integer and assign it to mainVolume
                    if (bytesRead == 0 || newVol < 0 || newVol > 100 || containsInvalidData) { // Check if the read was successful and if the value is within the valid range
                        buttons[7].text = "Corrupt"; // Show that the settings file is corrupt if the read fails
                    } else {
                        buttons[7].text = "Loaded"; // Show confirmation that the settings have been loaded
                        settingsApplied = false;
                        buttons[9].active = true;
                        aSettingHasChanged = true; // Settings have been loaded, need to apply them to the game, so the apply button is active now
                        buttons[9].active = true; // Settings have been loaded, time to apply them, so the apply button is active now
                        buttons[7].active = false; // Don't need to load settings, already have
                        mainVolume = newVol; // Set the main volume to the loaded value
                        sliders[0].value = mainVolume; // Set the volume slider to mainVolume
                    }
                } else {
                    buttons[7].text = "None"; // Show to the player that no settings file exists
                    buttons[7].active = false; // Grey out the load button, as there is no settings file to load
                }
            }
            break;
        case BTN_SAVE_SETTINGS: {
            if (std::filesystem::exists("settings.dat"))
                std::filesystem::remove("settings.dat"); // Delete the settings file if it already exists, so that it can be overwritten with new settings
            SDL_RWops* file = SDL_RWFromFile("settings.dat", "wb");
            if (file) {
                std::string volumeString = std::to_string((int)sliders[0].value); // Convert the volume slider value to a string
                SDL_RWwrite(file, volumeString.c_str(), sizeof(char), volumeString.size()); // Write the string to the file
                SDL_RWclose(file);
                buttons[8].text = "Saved"; // Show confirmation that the settings have been saved
                buttons[8].active = false;
            } else {
                buttons[8].text = "Error"; // Show an error message if the file could not be opened for writing
            }
            break;
        }
        case BTN_APPLY_SETTINGS:
            buttons[9].active = false; // Player has just applied settings, no need for apply button to be active anymore until a setting is changed again
            settingsApplied = true; // Player has applied settings, so that if they exit the settings panel without applying any changes, the changes will not revert
            originalVolumeSliderValue = sliders[0].value; // Prevent the volume slider from reverting, as it has been applied
            mainVolume = originalVolumeSliderValue; // Set the main volume to the value of the volume slider
            break;
        case BTN_TOGGLE_MINIMAP:
            minimapOffset = (minimapOffset == 0) ? -mapWidth : 0; // Toggle the minimap offset between 0 and -100 to show/hide the minimap
            break;
        case BTN_TERMINAL_EXIT:
            for (auto &button : buttons) {
                button.text = "null";
            }
            gameState = STATE_RUN;
            break;
        case BTN_TERMINAL_REDUCE:
            for (auto &button : buttons) {
                button.text = "null";
            }
            gameState = STATE_RUN;
            BetaReduce(redexes[currentTerminal.redexIndex]);
            FindRedexes();
            player.currentPower--;
            if (player.currentPower <= 0 && (int)redexes.size() > 0) {
                gameState = STATE_DEAD;
            } else if ((int)redexes.size() == 0) {
                gameState = STATE_WIN;
            }
            currentStatementString = ConvertNodeToString(rootNode);
            GenerateMap();
            SpawnEntities();
            currentLevel++;
            break;
        default:
            return;
    }
}

void UpdateSliders() {
    int mouseX, mouseY;
    SDL_GetMouseState(&mouseX, &mouseY);
    for (auto& slider : sliders) {
        if (!slider.handleActive) {continue;} // Skip inactive sliders

        // Check if a button is being pressed, and if so, don't update this slider
        bool aButtonIsAlreadyPressed = false;
        for (auto& b : buttons) {
            if (b.pressed) {
                aButtonIsAlreadyPressed = true;
            }
        }
        if (aButtonIsAlreadyPressed && IsMouseButtonPressed(1)) {
            continue;
        }

        // Check if a different slider is being changed, and if so, don't update this one
        bool aSliderIsAlreadyBeingChanged = false;
        for (auto& s : sliders) {
            if (s.handleGrabbed && s.text != slider.text) { // Make sure to ignore this slider, otherwise this slider will not be updated as soon as the player grabs its handle
                aSliderIsAlreadyBeingChanged = true;
            }
        }
        if (aSliderIsAlreadyBeingChanged && IsMouseButtonPressed(1)) {
            continue;
        }

        // Normalize slider's value for drawing the handle, as the width will not always be a clean 100
        float normalizedSliderValue = (slider.value / slider.maxValue) * slider.width;

        // Convert global mouse position to viewport mouse position
        float logical_x, logical_y;
        SDL_RenderWindowToLogical(renderer, mouseX, mouseY, &logical_x, &logical_y);

        // Declare handle attributes for easy access
        float handleWidth = 20;
        float handleHeight = slider.height*2;
        float handleX = (slider.x + normalizedSliderValue) - handleWidth/2;
        float handleY = (slider.y) - handleHeight/2 + slider.height*0.4;

        // Check if the mouse pointer position is inside the bounds of the handle (this line was too long to fit on the screen all at once)
        slider.handleHighlighted = ((int)(logical_x - cursor_hotspot.x-5) >= handleX && (int)(logical_x - cursor_hotspot.x+5) <= handleX + handleWidth &&
                          (int)(logical_y - cursor_hotspot.y-5) >= handleY && (int)(logical_y - cursor_hotspot.y+5) <= handleY + handleHeight);

        if (slider.handleHighlighted && IsMouseButtonPressed(1)) { // Clicking on the slider handle
            slider.handleGrabbed = true;
        } else if (slider.handleGrabbed && IsMouseButtonPressed(1)) { // Stay grabbed if the mouse button is held down and dragged
            slider.handleGrabbed = true;
        } else { // Release the handle, the slider is not in use anymore
            slider.handleGrabbed = false;
        }

        if (slider.handleGrabbed) { // If the slider handle is grabbed, update the slider handle to move with the mouse on its X axis, changing the slider's value
            normalizedSliderValue = logical_x - slider.x;

            if (normalizedSliderValue > slider.width) { // Make sure the slider handle does not go outside slider track bounds
                normalizedSliderValue = slider.width;
            } else if (normalizedSliderValue < slider.minValue) {
                normalizedSliderValue = slider.minValue;
            }
            
            slider.value = (normalizedSliderValue / slider.width) * slider.maxValue;

            if (slider.value < slider.minValue) { // Clamp slider value as well
                slider.value = slider.minValue;
            } else if (slider.value > slider.maxValue) {
                slider.value = slider.maxValue;
            }

            if (showSettings) { // If the settings panel is showing, the slider is the volume slider, so the apply button is active now that a setting has changed
                settingsApplied = false;
                aSettingHasChanged = true;
                buttons[9].active = true; // Allow setting to be applied (apply button set to active)
                buttons[7].active = true; // Settings have bene changed, they can be loaded again
                buttons[7].text = "Load"; // Reset the load button text to "Load" as settings can be loaded again
                buttons[8].active = true; // Same for save settings button
                buttons[8].text = "Save";
            }
        }
    }
}

void WriteString(std::ofstream& out, const std::string& str) {
    size_t len = str.size();
    out.write(reinterpret_cast<const char*>(&len), sizeof(size_t));
    if (len > 0) {
        out.write(str.data(), len);
    }
}

std::string ReadString(std::ifstream& in) {
    size_t len = 0;
    in.read(reinterpret_cast<char*>(&len), sizeof(size_t));
    std::string str(len, '\0');
    if (len > 0) {
        in.read(&str[0], len);
    }
    return str;
}

void WriteLambdaNode(std::ofstream& out, const LambdaNode* node) {
    bool exists = (node != nullptr);
    out.write(reinterpret_cast<const char*>(&exists), sizeof(bool));
    if (!exists) return;

    out.write(reinterpret_cast<const char*>(&node->type), sizeof(LambdaNodeType));
    WriteString(out, node->name);

    size_t childCount = node->children.size();
    out.write(reinterpret_cast<const char*>(&childCount), sizeof(size_t));
    for (const LambdaNode* child : node->children) {
        WriteLambdaNode(out, child);
    }
}

LambdaNode* ReadLambdaNode(std::ifstream& in) {
    bool exists = false;
    in.read(reinterpret_cast<char*>(&exists), sizeof(bool));
    if (!exists) return nullptr;

    LambdaNode* node = new LambdaNode();
    in.read(reinterpret_cast<char*>(&node->type), sizeof(LambdaNodeType));
    node->name = ReadString(in);

    size_t childCount = 0;
    in.read(reinterpret_cast<char*>(&childCount), sizeof(size_t));
    node->children.resize(childCount);
    for (size_t i = 0; i < childCount; ++i) {
        node->children[i] = ReadLambdaNode(in);
    }
    return node;
}

void SaveGameToMemory() {
    // std::ios::trunc is default, so this automatically overwrites save.dat
    std::ofstream out("save.dat", std::ios::binary | std::ios::trunc);
    if (!out.is_open()) return;

    const char saveHeader[] = {'L', 'C', 'S', 'A', 'V', 'E', '1', '\0'};
    out.write(saveHeader, sizeof(saveHeader));

    // 1. Save Player
    out.write(reinterpret_cast<const char*>(&player.x), sizeof(player.x));
    out.write(reinterpret_cast<const char*>(&player.y), sizeof(player.y));
    out.write(reinterpret_cast<const char*>(&player.dx), sizeof(player.dx));
    out.write(reinterpret_cast<const char*>(&player.dy), sizeof(player.dy));
    out.write(reinterpret_cast<const char*>(&player.prevDX), sizeof(player.prevDX));
    out.write(reinterpret_cast<const char*>(&player.prevDY), sizeof(player.prevDY));
    out.write(reinterpret_cast<const char*>(&player.moving), sizeof(player.moving));
    WriteString(out, player.spriteName);
    out.write(reinterpret_cast<const char*>(&player.speed), sizeof(player.speed));
    out.write(reinterpret_cast<const char*>(&player.maxHealth), sizeof(player.maxHealth));
    out.write(reinterpret_cast<const char*>(&player.currentHealth), sizeof(player.currentHealth));
    out.write(reinterpret_cast<const char*>(&player.currentPower), sizeof(player.currentPower));
    out.write(reinterpret_cast<const char*>(&player.xReload), sizeof(player.xReload));
    out.write(reinterpret_cast<const char*>(&player.intReload), sizeof(player.intReload));
    out.write(reinterpret_cast<const char*>(&player.hitbox), sizeof(player.hitbox));

    // 2. Save Entities
    size_t entityCount = entities.size();
    out.write(reinterpret_cast<const char*>(&entityCount), sizeof(size_t));
    for (const auto& e : entities) {
        WriteString(out, e.name);
        WriteString(out, e.spriteName);
        out.write(reinterpret_cast<const char*>(&e.x), sizeof(e.x));
        out.write(reinterpret_cast<const char*>(&e.y), sizeof(e.y));
        out.write(reinterpret_cast<const char*>(&e.speed), sizeof(e.speed));
        out.write(reinterpret_cast<const char*>(&e.damage), sizeof(e.damage));
        out.write(reinterpret_cast<const char*>(&e.maxHealth), sizeof(e.maxHealth));
        out.write(reinterpret_cast<const char*>(&e.currentHealth), sizeof(e.currentHealth));
        out.write(reinterpret_cast<const char*>(&e.detectionRange), sizeof(e.detectionRange));
        out.write(reinterpret_cast<const char*>(&e.giveUpTimer), sizeof(e.giveUpTimer));
        out.write(reinterpret_cast<const char*>(&e.hitbox), sizeof(e.hitbox));
        out.write(reinterpret_cast<const char*>(&e.pathTargetX), sizeof(e.pathTargetX));
        out.write(reinterpret_cast<const char*>(&e.pathTargetY), sizeof(e.pathTargetY));
    }

    // 3. Save 2D MapTiles
    out.write(reinterpret_cast<const char*>(&mapWidth), sizeof(mapWidth));
    out.write(reinterpret_cast<const char*>(&mapHeight), sizeof(mapHeight));
    out.write(reinterpret_cast<const char*>(&currentLevel), sizeof(currentLevel));
    size_t rows = mapTiles.size();
    out.write(reinterpret_cast<const char*>(&rows), sizeof(size_t));
    for (const auto& row : mapTiles) {
        size_t cols = row.size();
        out.write(reinterpret_cast<const char*>(&cols), sizeof(size_t));
        if (cols > 0) {
            out.write(reinterpret_cast<const char*>(row.data()), cols * sizeof(Tile));
        }
    }

    // 4. Save Lambda Simplification State
    WriteString(out, currentStatementString);
    out.write(reinterpret_cast<const char*>(&maxDepth), sizeof(maxDepth));
    out.write(reinterpret_cast<const char*>(&safeNameNum), sizeof(safeNameNum));
    WriteLambdaNode(out, rootNode);
    WriteLambdaNode(out, answerNode);

    out.close();
}

bool LoadGameIntoMemory() {
    if (!std::filesystem::exists("save.dat")) return false;

    std::ifstream in("save.dat", std::ios::binary);
    if (!in.is_open()) return false;

    const char saveHeader[] = {'L', 'C', 'S', 'A', 'V', 'E', '1', '\0'};
    char loadedHeader[sizeof(saveHeader)] = {};
    in.read(loadedHeader, sizeof(loadedHeader));
    if (!in || std::memcmp(loadedHeader, saveHeader, sizeof(saveHeader)) != 0) return false;

    // 1. Load Player
    in.read(reinterpret_cast<char*>(&player.x), sizeof(player.x));
    in.read(reinterpret_cast<char*>(&player.y), sizeof(player.y));
    in.read(reinterpret_cast<char*>(&player.dx), sizeof(player.dx));
    in.read(reinterpret_cast<char*>(&player.dy), sizeof(player.dy));
    in.read(reinterpret_cast<char*>(&player.prevDX), sizeof(player.prevDX));
    in.read(reinterpret_cast<char*>(&player.prevDY), sizeof(player.prevDY));
    in.read(reinterpret_cast<char*>(&player.moving), sizeof(player.moving));
    player.spriteName = ReadString(in);
    in.read(reinterpret_cast<char*>(&player.speed), sizeof(player.speed));
    in.read(reinterpret_cast<char*>(&player.maxHealth), sizeof(player.maxHealth));
    in.read(reinterpret_cast<char*>(&player.currentHealth), sizeof(player.currentHealth));
    in.read(reinterpret_cast<char*>(&player.currentPower), sizeof(player.currentPower));
    in.read(reinterpret_cast<char*>(&player.xReload), sizeof(player.xReload));
    in.read(reinterpret_cast<char*>(&player.intReload), sizeof(player.intReload));
    in.read(reinterpret_cast<char*>(&player.hitbox), sizeof(player.hitbox));
    if (!in) return false;

    // 2. Load Entities
    size_t entityCount = 0;
    in.read(reinterpret_cast<char*>(&entityCount), sizeof(size_t));
    entities.clear();
    entities.resize(entityCount);
    for (auto& e : entities) {
        e.name = ReadString(in);
        e.spriteName = ReadString(in);
        in.read(reinterpret_cast<char*>(&e.x), sizeof(e.x));
        in.read(reinterpret_cast<char*>(&e.y), sizeof(e.y));
        in.read(reinterpret_cast<char*>(&e.speed), sizeof(e.speed));
        in.read(reinterpret_cast<char*>(&e.damage), sizeof(e.damage));
        in.read(reinterpret_cast<char*>(&e.maxHealth), sizeof(e.maxHealth));
        in.read(reinterpret_cast<char*>(&e.currentHealth), sizeof(e.currentHealth));
        in.read(reinterpret_cast<char*>(&e.detectionRange), sizeof(e.detectionRange));
        in.read(reinterpret_cast<char*>(&e.giveUpTimer), sizeof(e.giveUpTimer));
        in.read(reinterpret_cast<char*>(&e.hitbox), sizeof(e.hitbox));
        in.read(reinterpret_cast<char*>(&e.pathTargetX), sizeof(e.pathTargetX));
        in.read(reinterpret_cast<char*>(&e.pathTargetY), sizeof(e.pathTargetY));
    }

    // 3. Load 2D MapTiles
    in.read(reinterpret_cast<char*>(&mapWidth), sizeof(mapWidth));
    in.read(reinterpret_cast<char*>(&mapHeight), sizeof(mapHeight));
    in.read(reinterpret_cast<char*>(&currentLevel), sizeof(currentLevel));
    size_t rows = 0;
    in.read(reinterpret_cast<char*>(&rows), sizeof(size_t));
    mapTiles.resize(rows);
    for (size_t i = 0; i < rows; ++i) {
        size_t cols = 0;
        in.read(reinterpret_cast<char*>(&cols), sizeof(size_t));
        mapTiles[i].resize(cols);
        if (cols > 0) {
            in.read(reinterpret_cast<char*>(mapTiles[i].data()), cols * sizeof(Tile));
        }
    }
    map = {mapWidth, mapHeight, 0, 0};
    mapPartitions.clear();
    if (!in) return false;

    // 4. Load Lambda Simplification State
    LambdaCleanup(); // Safely deletes old rootNode/answerNode and clears redexes/slots

    currentStatementString = ReadString(in);
    in.read(reinterpret_cast<char*>(&maxDepth), sizeof(maxDepth));
    in.read(reinterpret_cast<char*>(&safeNameNum), sizeof(safeNameNum));

    rootNode = ReadLambdaNode(in);
    answerNode = ReadLambdaNode(in);

    // Rebuild all pointer lists from the newly loaded rootNode
    FindSlots();
    FindRedexes();

    in.close();
    return in.good();
}