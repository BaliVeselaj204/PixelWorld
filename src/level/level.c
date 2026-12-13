#include "level/level.h"
#include "door/door.h"
#include "raylib.h"
#include <math.h>

#define DOOR_ALIGNMENT_THRESHOLD 20.0f

static const LevelConfig levelConfigs[LEVEL_COUNT] = {
    [LEVEL_1] = {.backgroundPath = "images/world/simple_background.png",
                 .doorPosition = {1450.0f, 570.0f},
                 .playerSpawnPosition = {100.0f, 600.0f},
                 .enemies = {{.spawnPosition = {700.0f, 600.0f}, .patrolLeft = 550.0f, .patrolRight = 950.0f}},
                 .enemyCount = 1},

    [LEVEL_2] = {.backgroundPath = "images/world/dark_fantasy_simple_background.png",
                 .doorPosition = {1200.0f, 570.0f},
                 .playerSpawnPosition = {200.0f, 600.0f}},

    [LEVEL_3] = {.backgroundPath = "images/world/fire_simple_background.png",
                 .doorPosition = {1000.0f, 570.0f},
                 .playerSpawnPosition = {300.0f, 600.0f}}};

void LevelInit(Level *level, LevelID levelID) {
    if (levelID < 0 || levelID >= LEVEL_COUNT) {
        return;
    }

    const LevelConfig *config = &levelConfigs[levelID];

    WorldInit(&level->world, config->backgroundPath);

    DoorInit(&level->exitDoor, config->doorPosition);

    level->playerSpawnPosition = config->playerSpawnPosition;

    level->enemyCount = config->enemyCount;

    for (int i = 0; i < level->enemyCount; i++) {
        EnemyInit(&level->enemies[i], config->enemies[i]);
    }
}

LevelEvent LevelUpdate(Level *level, Rectangle bounds, float deltaTime) {
    float playerCenterX = bounds.x + bounds.width / 2.0f;
    float doorCenterX = level->exitDoor.bounds.x + level->exitDoor.bounds.width / 2.0f;

    float distance = fabsf(playerCenterX - doorCenterX);

    if (distance <= DOOR_ALIGNMENT_THRESHOLD) {
        DoorOpen(&level->exitDoor);
    } else {
        DoorClose(&level->exitDoor);
    }

    DoorUpdate(&level->exitDoor, deltaTime);

    for (int i = 0; i < level->enemyCount; i++) {
        if (CheckCollisionRecs(bounds, level->enemies[i].bounds)) {
            return LEVEL_EVENT_PLAYER_HIT;
        }
    }

    if (distance <= DOOR_ALIGNMENT_THRESHOLD && level->exitDoor.state == DOOR_OPEN) {
        return LEVEL_EVENT_EXIT_REACHED;
    }

    // Update enemies
    for (int i = 0; i < level->enemyCount; i++) {
        EnemyUpdate(&level->enemies[i], deltaTime);
    }

    return LEVEL_EVENT_NONE;
}

void LevelDraw(Level *level) {
    WorldDraw(&level->world);
    DoorDraw(&level->exitDoor);

    // Draw enemies
    for (int i = 0; i < level->enemyCount; i++) {
        EnemyDraw(&level->enemies[i]);
    }
}

void LevelUnload(Level *level) {
    WorldUnload(&level->world);
    DoorUnload(&level->exitDoor);

    // Unload enemies
    for (int i = 0; i < level->enemyCount; i++) {
        EnemyUnload(&level->enemies[i]);
    }
}
