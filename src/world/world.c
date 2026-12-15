#include "world.h"
#include "collision/collision.h"
#include "config/layout.h"
#include "ground/ground.h"
#include "raylib.h"

void WorldInit(World *world, const char *backgroundPath, const char *groundTexturePath,
               const char *groundTileTexturePath) {
    world->platformCount = 0;
    world->decorationCount = 0;

    world->background = LoadTexture(backgroundPath);
    world->groundTileTexture = LoadTexture(groundTileTexturePath);
    GroundInit(&world->baseGround, (Vector2){0.0f, GROUND_POSITION_Y}, groundTexturePath);
}

void WorldDraw(World *world) {
    Rectangle source = {0.0f, 0.0f, (float)world->background.width, (float)world->background.height};
    Rectangle destination = {0.0f, 0.0f, (float)GetScreenWidth(), (float)GetScreenHeight()};
    DrawTexturePro(world->background, source, destination, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);

    for (int i = 0; i < world->decorationCount; i++) {
        DecorationDraw(&world->decorations[i]);
    }

    GroundDraw(&world->baseGround);
    for (int i = 0; i < world->platformCount; i++) {
        GroundPlatformDraw(&world->groundTileTexture, &world->platforms[i]);
    }
}

void WorldUnload(World *world) {
    UnloadTexture(world->background);
    UnloadTexture(world->groundTileTexture);
    GroundUnload(&world->baseGround);

    for (int i = 0; i < world->decorationCount; i++) {
        DecorationUnload(&world->decorations[i]);
    }
}

bool WorldAddPlatform(World *world, Vector2 position, int width) {
    if (world->platformCount >= MAX_GROUND_PLATFORMS) {
        return false;
    }

    GroundPlatformInit(&world->groundTileTexture, &world->platforms[world->platformCount], position, width);

    world->platformCount++;

    return true;
}

bool WorldCheckCollision(const World *world, const CollisionObject *object, Rectangle *collisionSurface) {
    if (CheckCollisionRecs(object->bounds, world->baseGround.bounds)) {
        *collisionSurface = world->baseGround.bounds;
        return true;
    }

    for (int i = 0; i < world->platformCount; i++) {
        if (GroundPlatformCheckCollision(&world->platforms[i], object, collisionSurface)) {
            return true;
        }
    }

    return false;
}

void WorldAddDecoration(World *world, const char *texturePath, Vector2 position) {
    if (world->decorationCount >= MAX_DECORATIONS) {
        return;
    }

    Decoration *decoration = &world->decorations[world->decorationCount];

    DecorationInit(decoration, texturePath, position);

    world->decorationCount++;
}
