#include "world.h"
#include "raylib.h"

void WorldInit(World *world) {
    world->background = LoadTexture("resources/images/world/simple_background.png");

    world->ground = (Rectangle){0.0f, 600.0f, (float)GetScreenWidth(), 200.0f};
}

void WorldDraw(World *world) {
    DrawTexture(world->background, 0, 0, WHITE);
    DrawRectangleRec(world->ground, DARKGREEN);
}

void WorldUnload(World *world) {
    UnloadTexture(world->background);
}
