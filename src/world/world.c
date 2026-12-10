#include "world.h"
#include "raylib.h"

void WorldInit(World *world) {
    world->background = LoadTexture("resources/images/world/simple_background.png");
}

void WorldDraw(World *world) {
    Rectangle source = {0.0f, 0.0f, (float)world->background.width, (float)world->background.height};

    Rectangle destination = {0.0f, 0.0f, (float)GetScreenWidth(), (float)GetScreenHeight()};

    DrawTexturePro(world->background, source, destination, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
}

void WorldUnload(World *world) {
    UnloadTexture(world->background);
}
