#ifndef WORLD_H
#define WORLD_H

#include "raylib.h"

typedef struct {
    Texture2D background;
    Rectangle ground;
} World;

void WorldInit(World *world);
void WorldDraw(World *world);
void WorldUnload(World *world);

#endif
