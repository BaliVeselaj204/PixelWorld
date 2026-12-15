#include "game/game.h"
#include "level/json_test.h"
#include "raylib.h"

#include "resource_dir.h" // utility header for SearchAndSetResourceDir

int main() {
    // Set flags before initializing window
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI | FLAG_WINDOW_MAXIMIZED | FLAG_WINDOW_RESIZABLE);

    // Create the window and OpenGL context
    InitWindow(1200, 720, "PixelWorld");

    // Utility function from resource_dir.h to find the resources folder and set
    // it as the current working directory so we can load from it
    SearchAndSetResourceDir("resources");
    JSONTest();

    // Initialize a game
    Game game;

    GameInit(&game);
    // game loop
    while (!WindowShouldClose() && !game.shouldClose) // run the loop until the user presses ESCAPE or
                                                      // presses the Close button on the window
    {
        float deltaTime = GetFrameTime();

        // Update game logic
        GameUpdate(&game, deltaTime);

        // drawing
        BeginDrawing();

        // Clear screen  between frames
        ClearBackground(BLACK);

        // Draw the game
        GameDraw(&game);

        // end the frame and get ready for the next one  (display frame, poll input,
        // etc...)
        EndDrawing();
    }

    // Unload everything
    GameUnload(&game);

    // destroy the window and cleanup the OpenGL context
    CloseWindow();
    return 0;
}
