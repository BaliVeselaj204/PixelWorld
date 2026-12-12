#ifndef WORLD_H
#define WORLD_H

#include "raylib.h"

typedef struct {
    Texture2D background;
} World;

void WorldInit(World *world, const char *backgroundPath);
void WorldDraw(World *world);
void WorldUnload(World *world);

#endif
