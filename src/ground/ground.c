#include "ground/ground.h"
#include "collision/collision.h"
#include "config/layout.h"
#include "raylib.h"

void GroundInit(Ground *ground, Vector2 position, const char *texturePath) {
    ground->texture = LoadTexture(texturePath);
    ground->position = position;

    ground->bounds = (Rectangle){0.0f, ground->position.y, GROUND_WIDTH, (float)GetScreenHeight()};
}

void GroundDraw(const Ground *ground) {
    DrawTexturePro(ground->texture, (Rectangle){0, 0, (float)ground->texture.width, (float)ground->texture.height},
                   (Rectangle){0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()}, (Vector2){0, 0}, 0.0f, WHITE);
}

void GroundUnload(Ground *ground) {
    UnloadTexture(ground->texture);
}
void GroundTileInit(const Texture2D *texture, GroundTile *tile, Vector2 position) {
    tile->position = position;
    tile->bounds = (Rectangle){position.x, position.y, (float)texture->width, (float)texture->height};
}

void GroundTileDraw(const Texture2D *texture, const GroundTile *tile) {
    DrawTexture(*texture, (int)tile->position.x, (int)tile->position.y, WHITE);
    // DrawRectangleLinesEx(tile->bounds, 2.0f, RED);
}

void GroundPlatformInit(const Texture2D *texture, GroundPlatform *platform, Vector2 position, int width) {
    platform->tileCount = 0;

    if (width <= 0) {
        return;
    }

    if (width > MAX_PLATFORM_TILES) {
        width = MAX_PLATFORM_TILES;
    }

    platform->tileCount = width;

    for (int i = 0; i < platform->tileCount; i++) {
        Vector2 tilePosition = {position.x + i * texture->width, position.y};
        GroundTileInit(texture, &platform->tiles[i], tilePosition);
    }
}

void GroundPlatformDraw(const Texture2D *texture, const GroundPlatform *platform) {
    for (int i = 0; i < platform->tileCount; i++) {
        GroundTileDraw(texture, &platform->tiles[i]);
    }
}

bool GroundPlatformCheckCollision(const GroundPlatform *platform, const CollisionObject *object,
                                  Rectangle *collisionSurface) {
    for (int i = 0; i < platform->tileCount; i++) {
        if (CheckCollisionRecs(object->bounds, platform->tiles[i].bounds)) {
            *collisionSurface = platform->tiles[i].bounds;
            return true;
        }
    }

    return false;
}
