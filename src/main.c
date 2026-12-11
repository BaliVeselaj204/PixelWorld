/*
Raylib example file.
This is an example main file for a simple raylib project.
Use this as a starting point or replace it with your code.

by Jeffery Myers is marked with CC0 1.0. To view a copy of this license, visit
https://creativecommons.org/publicdomain/zero/1.0/

*/

#include "game_state.h"
#include "menu/menu.h"
#include "player/player.h"
#include "raylib.h"
#include "world/world.h"

#include "resource_dir.h" // utility header for SearchAndSetResourceDir

int main() {
    // Set flags before initializing window
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI | FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_MAXIMIZED);

    // Create the window and OpenGL context
    InitWindow(1200, 720, "Hello Raylib");

    // Utility function from resource_dir.h to find the resources folder and set
    // it as the current working directory so we can load from it
    SearchAndSetResourceDir("resources");

    // Hiding the cursor above the window
    HideCursor();

    // Initialize menu
    Menu menu;
    MenuInit(&menu);

    // Initialize world
    World world;
    WorldInit(&world);

    // Initialize player
    Player player;
    PlayerInit(&player);

    // GameState
    GameState currentState = GAME_MENU;

    // game loop
    while (!WindowShouldClose()) // run the loop until the user presses ESCAPE or
                                 // presses the Close button on the window
    {
        float deltaTime = GetFrameTime();

        // UPDATE
        switch (currentState) {
        case GAME_MENU:
            if (MenuUpdate(&menu)) {
                currentState = GAME_PLAYING;
            }
            break;

        case GAME_PLAYING:
            PlayerUpdate(&player, deltaTime);
            break;

        case GAME_PAUSED:
            break;
        }

        // drawing
        BeginDrawing();

        // Clear screen  between frames
        ClearBackground(BLACK);

        switch (currentState) {
        case GAME_MENU:
            // Draw menu
            MenuDraw(&menu);
            break;

        case GAME_PLAYING:
            // Draw world
            WorldDraw(&world);
            // Draw player
            PlayerDraw(&player);
            break;

        case GAME_PAUSED:
            // Soon to be added
            break;
        }

        // draw some text using the default font
        // DrawText("Hello Raylib", 200, 200, 20, WHITE);

        // end the frame and get ready for the next one  (display frame, poll input,
        // etc...)
        EndDrawing();
    }

    // Unload Menu
    MenuUnload(&menu);

    // Unload player texture
    PlayerUnload(&player);

    // Unload world texture
    WorldUnload(&world);

    // destroy the window and cleanup the OpenGL context
    CloseWindow();
    return 0;
}
