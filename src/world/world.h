#ifndef WORLD_H
#define WORLD_H

#include "decoration/decoration.h"
#include "ground/ground.h"
#include "raylib.h"

#define MAX_GROUND_PLATFORMS 20
#define MAX_DECORATIONS 20

typedef struct {
    Texture2D background;
    Texture2D groundTileTexture;

    Ground baseGround;

    GroundPlatform platforms[MAX_GROUND_PLATFORMS];
    int platformCount;

    Decoration decorations[MAX_DECORATIONS];
    int decorationCount;
} World;

void WorldInit(World *world, const char *backgroundPath, const char *groundTexturePath,
               const char *groundTileTexturePath);
void WorldDraw(World *world);
void WorldUnload(World *world);
bool WorldAddPlatform(World *world, Vector2 position, int width);
bool WorldCheckCollision(const World *world, const CollisionObject *object, Rectangle *collisionSurface);
void WorldAddDecoration(World *world, const char *texturePath, Vector2 position);

#endif
