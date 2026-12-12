#include "world.h"
#include "raylib.h"

void WorldInit(World *world, const char *backgroundPath) {
    world->background = LoadTexture(backgroundPath);
}

void WorldDraw(World *world) {
    Rectangle source = {0.0f, 0.0f, (float)world->background.width, (float)world->background.height};

    Rectangle destination = {0.0f, 0.0f, (float)GetScreenWidth(), (float)GetScreenHeight()};

    DrawTexturePro(world->background, source, destination, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
}

void WorldUnload(World *world) {
    UnloadTexture(world->background);
}
