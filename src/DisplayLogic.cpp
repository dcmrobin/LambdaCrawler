#include "DisplayLogic.h"

int healthBarY = 30;
int hopTimer = 0;
void RenderPlayer() {
    if (player.dy == -1 && player.spriteName != "player_idle_back_hop") {
        player.spriteName = "player_idle_back"; // If player is facing north, show their back
    } else if (player.dy == 1 && player.spriteName != "player_idle_hop") { // Else show their front
        player.spriteName = "player_idle";
    }
    if ((player.dx == -1 || player.dx == 1) && (player.dy == 0) && player.spriteName != "player_idle_side_hop") {
        player.spriteName = "player_idle_side"; // If the player is facing east or west, show their side but only if they are not moving vertically
    }

    // Make the player hop if they are currently moving
    if (player.moving) {
        hopTimer++;
        if (hopTimer == 2) {
            player.spriteName = player.spriteName == "player_idle_back" ? "player_idle_back_hop" :
                player.spriteName == "player_idle" ? "player_idle_hop" : player.spriteName == "player_idle_side_hop" ? "player_idle_side" : player.spriteName;
        }
        if (hopTimer > 12) {
            player.spriteName = player.spriteName == "player_idle_back_hop" ? "player_idle_back" :
                player.spriteName == "player_idle_hop" ? "player_idle" : player.spriteName == "player_idle_side" ? "player_idle_side_hop" : player.spriteName;
        }
        if (hopTimer > 22) {
            hopTimer = 0;
        }
    } else {
        player.spriteName = player.spriteName == "player_idle_back_hop" ? "player_idle_back" :
            player.spriteName == "player_idle_hop" ? "player_idle" : player.spriteName == "player_idle_side_hop" ? "player_idle_side" : player.spriteName;
        hopTimer = 0;
    }

    extern int cameraX, cameraY;
    DrawSprite(player.spriteName, player.x - cameraX, player.y - cameraY, 16, 32); // Draw the current player sprite
}

void RenderEntities() {
    extern int cameraX, cameraY;
    for (auto& entity : entities) {
        if (entity.currentHealth <= 0) {
            continue; // Entity is dead
        }
        if (IsVisibleFromPosition((player.x + player.hitbox.x + player.hitbox.width / 2) / tileSize, (player.y + player.hitbox.y + player.hitbox.height / 2) / tileSize, entity.x / tileSize, entity.y / tileSize)) { // Only draw the entity if it is within the player's line of sight
            DrawSprite(entity.spriteName, entity.x - cameraX, entity.y - cameraY, entity.hitbox.width, entity.hitbox.height, CalculateBrightness(entity.x / tileSize, entity.y / tileSize, player.x / tileSize, player.y / tileSize, true));
        }
    }
}

void RenderProjectiles() {
    extern int cameraX, cameraY;
    for (auto& projectile : projectiles) {
        if (projectile.lifetime <= 0) {
            continue;
        }
        DrawSprite(projectile.spriteName, projectile.x - cameraX, projectile.y - cameraY, projectile.hitbox.width, projectile.hitbox.height, CalculateBrightness(projectile.x / tileSize, projectile.y / tileSize, player.x / tileSize, player.y / tileSize, true));
    }
}

void ShowStatement() {
    // Draw the current statement string in a text box above the button
    DrawTextBox(defaultFont, currentStatementString, LOGICAL_WIDTH / 2, LOGICAL_HEIGHT / 2 - 50, 200, 40, {255, 255, 255}, 0.3f, ALIGN_CENTER);
    DrawTextBox(defaultFont, "This is the lambda statement you are to simplify. Good luck.", LOGICAL_WIDTH / 2, LOGICAL_HEIGHT / 2, 200, 40, {255, 255, 255}, 0.3f, ALIGN_CENTER);
    for (int i = 0; i < 3; i++) {
        buttons[i].text = "null";
    }
    buttons[3].text = "Continue"; // Set the text of the continue button to "Continue"
    buttons[3].action = BTN_START_GAME; // Set the action of the continue button to BTN_START_GAME, which will put the player into the game
    buttons[3].x = (LOGICAL_WIDTH / 2 - buttons[3].width / 2); // Position the continue button in the middle of the screen
    buttons[3].y = (LOGICAL_HEIGHT / 2) + 20;
    buttons[3].active = true; // Activate the continue button so it can be pressed
}

void RenderTerminal() {
    for (auto& button : buttons) {
        button.text = "null";
    } // Make all buttons null so that only the ones on this screen are rendered
    DrawSprite("terminal_screen", 0, 0, LOGICAL_WIDTH, LOGICAL_HEIGHT); // Draw the background sprite
    // Draw "RDX-TERMINAL_", suffixed with the terminals coordinates to make a unique name for the terminal
    DrawText(defaultFont, "RDX-TERMINAL_" + std::to_string(currentTerminal.tile.x) + std::to_string(currentTerminal.tile.y), LOGICAL_WIDTH / 2, LOGICAL_HEIGHT / 2 - 70, {106, 190, 48}, 0.6f, ALIGN_CENTER);
    LambdaNode* redex = *redexes[currentTerminal.redexIndex];
    // Separate bits of the current statement string (necessary for drawing in coloured text)
    std::string redexString = ConvertNodeToString(redex);
    std::string beforeRedex = currentStatementString.substr(0, currentStatementString.find(redexString));
    std::string atRedex = currentStatementString.substr(beforeRedex.length(), redexString.length());
    std::string afterRedex = currentStatementString.substr(beforeRedex.length() + atRedex.length(), currentStatementString.length());
    // Draw the current statement with the specific redex highlighted in red
    DrawColoredText(
        defaultFont,
        {
            {beforeRedex + " ", {106, 190, 48}},
            {atRedex, {255, 0, 0}},
            {" " + afterRedex, {106, 190, 48}}
        },
        LOGICAL_WIDTH / 2,
        LOGICAL_HEIGHT / 2 - 50,
        0.2f,
        ALIGN_CENTER
    );
    // Set up the two buttons, REDUCE (reduces the statement and thereby generates a new level), and EXIT (exits the terminal, leaving the current level unchanged)
    buttons[3].text = "REDUCE";
    buttons[3].action = BTN_TERMINAL_REDUCE;
    buttons[3].x = (LOGICAL_WIDTH / 2 - buttons[3].width / 2);
    buttons[3].y = (LOGICAL_HEIGHT / 2) + 20;
    buttons[3].active = true;
    buttons[1].text = "EXIT";
    buttons[1].action = BTN_TERMINAL_EXIT;
    buttons[1].x = (LOGICAL_WIDTH / 2 - buttons[3].width / 2);
    buttons[1].y = (LOGICAL_HEIGHT / 2) + 40;
    buttons[1].active = true;
}

void RenderDeathScreen() {
    for (auto& button : buttons) {
        button.text = "null";
    }
    DrawSprite("death_screen", 0, 0, LOGICAL_WIDTH, LOGICAL_HEIGHT);
    std::string causeOfDeath = "";
    if (player.currentPower == 0) {
        causeOfDeath = "INSUFFICIENT POWER";
    } else if (player.currentHealth <= 0) {
        causeOfDeath = "CORRUPTION";
    }
    DrawTextBox(defaultFont, "YOU DIED. CAUSE OF DEATH: " + causeOfDeath, LOGICAL_WIDTH/2, LOGICAL_HEIGHT/2, 100, 50, {255, 0, 0, 255}, 0.3, ALIGN_CENTER);
    buttons[3].text = "RESTART";
    buttons[3].action = BTN_SHOW_STATEMENT;
    buttons[3].x = (LOGICAL_WIDTH / 2 - buttons[3].width / 2);
    buttons[3].y = (LOGICAL_HEIGHT / 2) + 40;
    buttons[3].active = true;
}

void RenderWinScreen() {
    for (auto& button : buttons) {
        button.text = "null";
    }
    DrawTextBox(defaultFont, "Congratulations! You simplified the Lambda statement completely: " + currentStatementString, LOGICAL_WIDTH/2, LOGICAL_HEIGHT/2, 100, 50, {0, 255, 0, 255}, 0.3, ALIGN_CENTER);
    buttons[3].text = "RESTART";
    buttons[3].action = BTN_SHOW_STATEMENT;
    buttons[3].x = (LOGICAL_WIDTH / 2 - buttons[3].width / 2);
    buttons[3].y = (LOGICAL_HEIGHT / 2) + 40;
    buttons[3].active = true;
}

void RenderMap() {
    // Get player tile position
    extern int cameraX, cameraY;
    const Hitbox playerHitbox = player.getWorldHitbox();
    const int playerTileX = (playerHitbox.x + playerHitbox.width / 2) / tileSize;
    const int playerTileY = (playerHitbox.y + playerHitbox.height / 2) / tileSize;

    // Only draw tiles that are within the camera's view
    const int startX = std::max(0, cameraX / tileSize);
    const int endX = std::min(cameraX / tileSize + (LOGICAL_WIDTH / tileSize) + 1, mapWidth);
    const int startY = std::max(0, cameraY / tileSize);
    const int endY = std::min(cameraY / tileSize + (LOGICAL_HEIGHT / tileSize) + 1, mapHeight);

    // Draw tiles inside viewport
    for (int x = startX; x < endX; x++) {
        for (int y = startY; y < endY; y++) {
            Tile& tile = mapTiles[x][y]; // Reference current map tile for easy access
            const bool visited = tile.brightness > 0.0f; // Have a "visited" value that is true if the tile's brightness is above zero
            // Calculate brightness of the current tile based on player line-of-sight, proximity, and surrounding tiles' brightness
            tile.brightness = CalculateBrightness(x, y, playerTileX, playerTileY, visited);
            int drawX = mapTiles[x][y].x - cameraX;
            int drawY = mapTiles[x][y].y - cameraY;
            
            // Draw tile based on its brightness and type
            switch (mapTiles[x][y].type) {
                case GROUND:
                    DrawSprite("tile_ground", drawX, drawY, mapTiles[x][y].width, mapTiles[x][y].height, mapTiles[x][y].brightness);
                    break;
                case WALL:
                    DrawSprite("tile_wall", drawX, drawY, mapTiles[x][y].width, mapTiles[x][y].height, mapTiles[x][y].brightness);
                    break;
                case WALL_TOP:
                    DrawSprite("tile_wall_top", drawX, drawY, mapTiles[x][y].width, mapTiles[x][y].height, mapTiles[x][y].brightness);
                    break;
                case CHUTE_CLOSED:
                    DrawSprite("tile_chute_closed", drawX, drawY, mapTiles[x][y].width, mapTiles[x][y].height, mapTiles[x][y].brightness);
                    break;
                case CHUTE_OPEN:
                    DrawSprite("tile_chute_open", drawX, drawY, mapTiles[x][y].width, mapTiles[x][y].height, mapTiles[x][y].brightness);
                    break;
                case TERMINAL:
                    DrawSprite("tile_terminal", drawX, drawY, mapTiles[x][y].width, mapTiles[x][y].height, mapTiles[x][y].brightness);
                    break;
                default:
                    DrawSprite("tile", drawX, drawY, mapTiles[x][y].width, mapTiles[x][y].height, mapTiles[x][y].brightness);
                    break;
            }
        }
    }
}

void RenderMenu() {
    DrawSprite("menu_splash", 0, 0, LOGICAL_WIDTH, LOGICAL_HEIGHT); // Draw the menu splash screen background to the width and height of the viewport
    DrawSprite("title_sprite", 0, 0, 150, 70); // Draw the "LAMBDA CRAWLER" title graphic at the top left of the viewport
    // Moved the RenderButtons call back to the main loop, as nothing will be drawn on top of buttons
    if (showSettings) {
        DrawSprite("button", LOGICAL_WIDTH/2 - 30, LOGICAL_HEIGHT/2 - 130, 100, 240); // Draw the settings panel sprite if showSettings is true (button sprite used for now)
        DrawText(defaultFont, "Settings", LOGICAL_WIDTH/2 + 10, LOGICAL_HEIGHT/2 - 50, {63, 63, 63}, 0.5, ALIGN_CENTER); // Draw settings panel header

        // Set up exit settings button
        buttons[4].text = ""; // Exit settings button has no text on it
        // Set the action for the exit settings button to BTN_HIDE_SETTINGS, which sets the showSettings flag to false, hiding the settings panel
        buttons[4].action = BTN_HIDE_SETTINGS;
        // Position the exit settings button at the top right of the settings panel
        buttons[4].x = LOGICAL_WIDTH/2 + 48;
        buttons[4].y = LOGICAL_HEIGHT/2 - 60;
        // Set the exit button's scale to square
        buttons[4].width = 20;
        buttons[4].height = 20;

        // Set up volume slider
        sliders[0].text = "Volume: "; // Set the label for the volume slider
        // Set the volume slider's width and height
        sliders[0].width = 70;
        sliders[0].height = 10;
        // Position volume slider underneath the settings header
        sliders[0].x = LOGICAL_WIDTH/2 - sliders[0].width/2 + 20;
        sliders[0].y = LOGICAL_HEIGHT/2 - 30;

        // Set up window mode options
        DrawText(defaultFont, "Window mode:", LOGICAL_WIDTH/2 + 20, LOGICAL_HEIGHT/2 - 15, {63, 63, 63}, 0.3, ALIGN_CENTER); // Window options header
        // Fullscreen button
        buttons[5].text = "Fullscreen";
        buttons[5].textSize = 0.2f;
        buttons[5].action = BTN_FULLSCREEN;
        buttons[5].x = LOGICAL_WIDTH/2 - 20;
        buttons[5].y = LOGICAL_HEIGHT/2 - 15;
        buttons[5].width = 40;
        buttons[5].height = 20;
        // Windowed button
        buttons[6].text = "Windowed";
        buttons[6].textSize = 0.2f;
        buttons[6].action = BTN_WINDOWED;
        buttons[6].x = LOGICAL_WIDTH/2 + 20;
        buttons[6].y = LOGICAL_HEIGHT/2 - 15;
        buttons[6].width = 40;
        buttons[6].height = 20;
        // Privacy agreement text box
        //DrawTextBox(defaultFont, "By playing this game as a student, you accept that your player data will be uploaded to a database for inspection.",
        //    LOGICAL_WIDTH/2 + 20, LOGICAL_HEIGHT/2 + 10, 70, 100, {63, 63, 63}, 0.15f, ALIGN_CENTER); // Again, didn't fit the whole line on the screen so I split it
        // Load settings button
        buttons[7].text = buttons[7].text == "Loaded" || buttons[7].text == "None" || buttons[7].text == "Corrupt" ? buttons[7].text : "Load";
        buttons[7].textSize = 0.2f;
        buttons[7].action = BTN_LOAD_SETTINGS;
        buttons[7].x = LOGICAL_WIDTH/2 - 22;
        buttons[7].y = LOGICAL_HEIGHT/2 + 25;
        buttons[7].width = 25;
        buttons[7].height = 20;
        // Save settings button
        buttons[8].text = buttons[8].text == "Saved" || buttons[8].text == "Error" ? buttons[8].text : "Save";
        buttons[8].textSize = 0.2f;
        buttons[8].action = BTN_SAVE_SETTINGS;
        buttons[8].x = LOGICAL_WIDTH/2 + 8;
        buttons[8].y = LOGICAL_HEIGHT/2 + 25;
        buttons[8].width = 25;
        buttons[8].height = 20;
        // Apply settings button
        buttons[9].text = settingsApplied ? "Applied" : "Apply";
        buttons[9].textSize = 0.2f;
        buttons[9].action = BTN_APPLY_SETTINGS;
        buttons[9].x = LOGICAL_WIDTH/2 + 38;
        buttons[9].y = LOGICAL_HEIGHT/2 + 25;
        buttons[9].width = 25;
        buttons[9].height = 20;
        if (!aSettingHasChanged) { // If the player hasn't changed any settings yet...
            buttons[9].active = false; // ...grey out the apply button, as there is nothing to apply yet
        }
    } else {
        sliders[0].text = "null"; // Hide the volume slider when the settings panel is not showing
        buttons[7].active = true; // Reactivate the load settings button for if the player reopens the settings panel
        buttons[8].active = true; // Same for save settings button
    }
}

void RenderButtons() {
    for (auto& button : buttons) {
        if (button.text == "null") continue; // Skip uninitialized buttons
        DrawSprite(button.spriteName, button.x, button.y, button.width, button.height); // Draw the button sprite at the button's position

        // Draw the button's text centered on the button
        int centerX = button.x + (button.width / 2);
        int centerY = button.y + (button.height / 2);
        if (button.text != "") {
            DrawText(defaultFont, button.text, centerX, button.pressed || !button.active ? centerY + 1 : centerY, button.textColor, button.textSize, ALIGN_CENTER);
        }
    }
}

void RenderSliders() {
    for (auto& slider : sliders) {
        if (slider.text == "null") continue; // Skip uninitialized sliders

        // Normalize slider's value for drawing the handle, as the width will not always be a clean 100
        float normalizedSliderValue = (slider.value / slider.maxValue) * slider.width;

        // Draw slider label with value printed as well- example: "Volume: 45"
        DrawText(defaultFont, slider.text + std::to_string((int)slider.value), slider.x, slider.y - slider.height, slider.textColor, 0.3, ALIGN_LEFT);
        
        // Draw the slider's background with a height of slightly less than the sliders actual height
        FillRect(slider.x, slider.y, slider.width, slider.height*0.8, {0, 0, 0, 255});
        FillRect(slider.x + normalizedSliderValue, slider.y - (slider.height*0.2)/2, 6, slider.height, {89, 86, 82, 255}); // Draw the slider's handle's outline
        // Draw the slider's handle in the appropriate colour depending on if it is active, grabbed, or highlighted
        SDL_Color handleColour = {155, 173, 183, 255};
        if (slider.handleHighlighted) {
            handleColour = {203, 219, 252, 255};
        }
        if (slider.handleGrabbed || !slider.handleActive) {
            handleColour = {89, 86, 82, 255};
        }
        FillRect((slider.x + normalizedSliderValue) + (6 * 0.2)/2, (slider.y - (slider.height*0.2)/2) + (slider.height * 0.2)/2, 6 * 0.8, slider.height * 0.8, handleColour);
    }
}

void DrawMinimap() {
    int minimapSize = mapWidth;
    int minimapElementX = LOGICAL_WIDTH - 1 + minimapOffset;
    // Set up minimap button
    buttons[0].text = minimapOffset == 0 ? "Minimap" : "Close";
    buttons[0].action = BTN_TOGGLE_MINIMAP;
    buttons[0].width = 50;
    buttons[0].x = (LOGICAL_WIDTH / 2) + 160 + minimapOffset - buttons[0].width;
    buttons[0].y = (LOGICAL_HEIGHT / 2) - 125;
    buttons[0].active = true;
    healthBarY = 30;
    if (minimapOffset != 0) { // Only draw the minimap if it is shown
        FillRect(minimapElementX, 1, minimapSize + 2, minimapSize + 2, {75, 105, 47, 255}); // Draw the background
        healthBarY = 80;
        // Loop through the whole map to get the brightness value of each tile
        for (int x = 0; x < mapWidth; x++) {
            for (int y = 0; y < mapHeight; y++) {
                int minimapX = LOGICAL_WIDTH - minimapSize + (x * minimapSize / mapWidth);
                int minimapY = (y * minimapSize / mapHeight) + 2;
                bool discovered = (Uint8)(mapTiles[x][y].brightness == 0.0f);
                bool playerTile = (x == (player.x + player.hitbox.width / 2) / tileSize && y == ((player.y + player.hitbox.height * 7) / tileSize));
                // Declare the colours of each tile type, but have them all be black if they haven't been visited
                Uint8 floorColour = discovered ? 0 : playerTile ? 255 : 20;
                Uint8 wallColour = discovered ? 0 : playerTile ? 255 : 63;
                Uint8 chuteColour = discovered ? 0 : playerTile ? 255 : 63;
                // Draw the tiles using squares depending on their colour and position
                switch (mapTiles[x][y].type) {
                    case GROUND:
                        FillRect(minimapX, minimapY, 1, 1, {floorColour, floorColour, floorColour, 255});
                        break;
                    case WALL:
                        FillRect(minimapX, minimapY, 1, 1, {wallColour, wallColour, wallColour, 255});
                        break;
                    case WALL_TOP:
                        FillRect(minimapX, minimapY, 1, 1, {wallColour, wallColour, wallColour, 255});
                        break;
                    case CHUTE_CLOSED:
                        FillRect(minimapX, minimapY, 1, 1, {chuteColour, chuteColour, chuteColour, 255});
                        break;
                    case CHUTE_OPEN:
                        FillRect(minimapX, minimapY, 1, 1, {chuteColour, chuteColour, chuteColour, 255});
                        break;
                    case TERMINAL:
                        FillRect(minimapX, minimapY, 1, 1, {(Uint8)(discovered ? 0 : 255), (Uint8)(playerTile ? 255 : 0), (Uint8)(playerTile ? 255 : 0), 255});
                        break;
                    default:
                        FillRect(minimapX, minimapY, 1, 1, {0, 0, 0, 255});
                        break;
                }
            }
        }
    }
}

void DrawPlayerStats() {
    FillRect(214, healthBarY - 1, 102, 12, {100, 100, 100, 255});
    FillRect(215, healthBarY, player.currentHealth, 10, {255, 0, 0, 255});
    DrawText(defaultFont, "HP:", 200, healthBarY, {255, 255, 255, 255}, 0.3, ALIGN_LEFT); // Draw the healthbar
    DrawSprite("battery", 285, healthBarY + 20, 16, 16, 1.0f); // Draw the battery sprite to indicate power level of player
    DrawText(defaultFont, ": " + std::to_string(player.currentPower), 310, healthBarY + 25, {255, 255, 255, 255}, 0.3, ALIGN_RIGHT); // The current power level
}

void RenderPlayerUI() {
    // Draw a minimap in the top right corner of the screen, showing the player's position and the surrounding area
    DrawMinimap();
    UpdateButtons();
    UpdateSliders();
    DrawPlayerStats();
    DrawTextBox(defaultFont, currentStatementString, 90, 10, 180, 40, {255, 255, 255}, 0.3f, ALIGN_CENTER); // Draw the current lambda statement in the top left
    
    int zOffset = IsKeyPressed(KEY_Z, true) ? 2 : 0;
    int xOffset = IsKeyPressed(KEY_X, true) ? 2 : 0; // In order to show a little animation when either z or x are pressed

    // Draw text to indicate what z and x do- they fire separate projectiles (different projectiles required depending on the enemy being fought)
    DrawText(defaultFont, "[Z]:", 20, LOGICAL_HEIGHT - 20 + zOffset, {255, (Uint8)(player.xReload != 1 ? 0 : 255), (Uint8)(player.xReload != 1 ? 0 : 255)}, 0.4f, ALIGN_CENTER);
    DrawText(defaultFont, "[X]:", 60, LOGICAL_HEIGHT - 20 + xOffset, {255, (Uint8)(player.intReload != 1 ? 0 : 255), (Uint8)(player.intReload != 1 ? 0 : 255)}, 0.4f, ALIGN_CENTER);
    DrawSprite("player_projectile_x_squared", 30, LOGICAL_HEIGHT - 25, 8, 8, player.xReload);
    DrawSprite("player_projectile_int", 70, LOGICAL_HEIGHT - 25, 16, 8, player.intReload);

    // Set up the pause button (which turns into the quit button when pause is pressed)
    buttons[2].text = showSettings ? "Quit" : "Pause";
    buttons[2].action = showSettings ? BTN_QUIT_APPLICATION : BTN_SHOW_SETTINGS;
    buttons[2].x = showSettings ? (LOGICAL_WIDTH / 2) - 30 : LOGICAL_WIDTH - 50;
    buttons[2].y = showSettings ? (LOGICAL_HEIGHT / 2) : LOGICAL_HEIGHT - 50;
    buttons[2].width = 50;
    buttons[2].active = true;

    // When the pause button is pressed
    if (showSettings) {
        DrawSprite("button", LOGICAL_WIDTH/2 - 40, LOGICAL_HEIGHT/2 - 130, 120, 240); // Draw the settings panel sprite if showSettings is true (button sprite used for now)
        DrawText(defaultFont, "Paused", LOGICAL_WIDTH/2 + 10, LOGICAL_HEIGHT/2 - 50, {63, 63, 63}, 0.5, ALIGN_CENTER); // Draw settings panel header

        // Set up exit settings button
        buttons[4].text = ""; // Exit settings button has no text on it
        // Set the action for the exit settings button to BTN_HIDE_SETTINGS, which sets the showSettings flag to false, hiding the settings panel
        buttons[4].action = BTN_HIDE_SETTINGS;
        // Position the exit settings button at the top right of the settings panel
        buttons[4].x = LOGICAL_WIDTH/2 + 48;
        buttons[4].y = LOGICAL_HEIGHT/2 - 60;
        // Set the exit button's scale to square
        buttons[4].width = 20;
        buttons[4].height = 20;

        buttons[10].action = BTN_SAVE_GAME;
        buttons[10].x = (LOGICAL_WIDTH / 2) + 20;
        buttons[10].y = LOGICAL_HEIGHT / 2;
        buttons[10].width = 50;
        buttons[10].text = "Save";
        buttons[10].active = true;
        // Set up volume slider
        sliders[0].text = "Volume: "; // Set the label for the volume slider
        // Set the volume slider's width and height
        sliders[0].width = 70;
        sliders[0].height = 10;
        // Position volume slider underneath the settings header
        sliders[0].x = LOGICAL_WIDTH/2 - sliders[0].width/2 + 20;
        sliders[0].y = LOGICAL_HEIGHT/2 - 30;

        // Set up window mode options
        DrawText(defaultFont, "Window mode:", LOGICAL_WIDTH/2 + 20, LOGICAL_HEIGHT/2 - 15, {63, 63, 63}, 0.3, ALIGN_CENTER); // Window options header
        // Fullscreen button
        buttons[5].text = "Fullscreen";
        buttons[5].textSize = 0.2f;
        buttons[5].action = BTN_FULLSCREEN;
        buttons[5].x = LOGICAL_WIDTH/2 - 20;
        buttons[5].y = LOGICAL_HEIGHT/2 - 15;
        buttons[5].width = 40;
        buttons[5].height = 20;
        // Windowed button
        buttons[6].text = "Windowed";
        buttons[6].textSize = 0.2f;
        buttons[6].action = BTN_WINDOWED;
        buttons[6].x = LOGICAL_WIDTH/2 + 20;
        buttons[6].y = LOGICAL_HEIGHT/2 - 15;
        buttons[6].width = 40;
        buttons[6].height = 20;
        // Privacy agreement text box
        //DrawTextBox(defaultFont, "By playing this game as a student, you accept that your player data will be uploaded to a database for inspection.",
        //    LOGICAL_WIDTH/2 + 20, LOGICAL_HEIGHT/2 + 10, 70, 100, {63, 63, 63}, 0.15f, ALIGN_CENTER); // Again, didn't fit the whole line on the screen so I split it
        // Load settings button
        /*buttons[7].text = buttons[7].text == "Loaded" || buttons[7].text == "None" || buttons[7].text == "Corrupt" ? buttons[7].text : "Load";
        buttons[7].textSize = 0.2f;
        buttons[7].action = BTN_LOAD_SETTINGS;
        buttons[7].x = LOGICAL_WIDTH/2 - 22;
        buttons[7].y = LOGICAL_HEIGHT/2 + 25;
        buttons[7].width = 25;
        buttons[7].height = 20;
        // Save settings button
        buttons[8].text = buttons[8].text == "Saved" || buttons[8].text == "Error" ? buttons[8].text : "Save";
        buttons[8].textSize = 0.2f;
        buttons[8].action = BTN_SAVE_SETTINGS;
        buttons[8].x = LOGICAL_WIDTH/2 + 8;
        buttons[8].y = LOGICAL_HEIGHT/2 + 25;
        buttons[8].width = 25;
        buttons[8].height = 20;*/
        // Apply settings button
        buttons[9].text = settingsApplied ? "Applied" : "Apply";
        buttons[9].textSize = 0.2f;
        buttons[9].action = BTN_APPLY_SETTINGS;
        buttons[9].x = LOGICAL_WIDTH/2 + 8;
        buttons[9].y = LOGICAL_HEIGHT/2 + 25;
        buttons[9].width = 25;
        buttons[9].height = 20;
        if (!aSettingHasChanged) { // If the player hasn't changed any settings yet...
            buttons[9].active = false; // ...grey out the apply button, as there is nothing to apply yet
        }
    } else {
        sliders[0].text = "null"; // Hide the volume slider when the settings panel is not showing
        buttons[7].active = true; // Reactivate the load settings button for if the player reopens the settings panel
        buttons[8].active = true; // Same for save settings button
    }
    RenderButtons();
    RenderSliders();
}