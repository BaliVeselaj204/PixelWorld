#ifndef LEVEL_H
#define LEVEL_H

#include "door/door.h"
#include "enemy/enemy.h"
#include "key/key.h"
#include "player/player.h"
#include "raylib.h"
#include "world/world.h"

#define MAX_ENEMIES 10

typedef struct {
    const char *texturePath;
    Vector2 position;
} DecorationConfig;

typedef enum {
    LEVEL_EVENT_NONE,
    LEVEL_EVENT_EXIT_REACHED,
    LEVEL_EVENT_PLAYER_HIT
} LevelEvent;

typedef enum {
    LEVEL_1,
    LEVEL_2,
    LEVEL_3,
    LEVEL_COUNT
} LevelID;

typedef struct {
    Vector2 position;
    int width;
} GroundPlatformConfig;

typedef struct {
    const char *backgroundPath;
    const char *groundTexturePath;
    const char *groundTileTexturePath;

    Vector2 playerSpawnPosition;
    Vector2 doorPosition;
    Vector2 keyPosition;

    EnemyConfig enemies[MAX_ENEMIES];
    int enemyCount;

    GroundPlatformConfig platforms[MAX_GROUND_PLATFORMS];
    int platformCount;

    DecorationConfig decorations[MAX_DECORATIONS];
    int decorationCount;
} LevelConfig;

typedef struct {
    World world;
    Door exitDoor;
    Key key;

    Vector2 playerSpawnPosition;

    Enemy enemies[MAX_ENEMIES];
    int enemyCount;
} Level;

void LevelInit(Level *level, LevelID levelID);
LevelEvent LevelUpdate(Level *level, Player *player, float deltaTime);
void LevelDraw(Level *level);
void LevelUnload(Level *level);

#endif
