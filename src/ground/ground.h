#ifndef GROUND_H
#define GROUND_H

#include "collision/collision.h"
#include "raylib.h"

#define MAX_PLATFORM_TILES 50

typedef struct {
    Vector2 position;
    Rectangle bounds;
} GroundTile;

typedef struct {
    Texture2D texture;
    Vector2 position;
    Rectangle bounds;
} Ground;

typedef struct {
    Texture2D texture;
    GroundTile tiles[MAX_PLATFORM_TILES];
    int tileCount;
} GroundPlatform;

void GroundInit(Ground *ground, Vector2 position, const char *texturePath);
void GroundDraw(const Ground *ground);
void GroundUnload(Ground *ground);

void GroundTileInit(const Texture2D *texture, GroundTile *tile, Vector2 position);
void GroundTileDraw(const Texture2D *texture, const GroundTile *tile);
void GroundTileUnload(GroundTile *tile, Ground ground);

void GroundPlatformInit(const Texture2D *texture, GroundPlatform *platform, Vector2 position, int width);
void GroundPlatformDraw(const Texture2D *texture, const GroundPlatform *platform);

bool GroundPlatformCheckCollision(const GroundPlatform *platform, const CollisionObject *object,
                                  Rectangle *collisionSurface);

#endif
