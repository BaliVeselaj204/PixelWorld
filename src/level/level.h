#ifndef LEVEL_H
#define LEVEL_H

#include "door/door.h"
#include "enemy/enemy.h"
#include "raylib.h"
#include "world/world.h"

#define MAX_ENEMIES 10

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
    const char *backgroundPath;
    Vector2 doorPosition;
    Vector2 playerSpawnPosition;

    EnemyConfig enemies[MAX_ENEMIES];
    int enemyCount;
} LevelConfig;

typedef struct {
    World world;
    Door exitDoor;
    Vector2 playerSpawnPosition;

    Enemy enemies[MAX_ENEMIES];
    int enemyCount;
} Level;

void LevelInit(Level *level, LevelID levelID);
LevelEvent LevelUpdate(Level *level, Rectangle bounds, float deltaTime);
void LevelDraw(Level *level);
void LevelUnload(Level *level);

#endif
