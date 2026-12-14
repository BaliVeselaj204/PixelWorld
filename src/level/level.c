#include "level/level.h"
#include "door/door.h"
#include "enemy/enemy_behavior_types.h"
#include "player/player.h"
#include "raylib.h"
#include <math.h>

#define DOOR_ALIGNMENT_THRESHOLD 20.0f

static const LevelConfig levelConfigs[LEVEL_COUNT] = {
    [LEVEL_1] = {.backgroundPath = "images/world/simple_background.png",
                 .groundTexturePath = "images/world/simple_ground.png",
                 .groundTileTexturePath = "images/world/ground_tile.png",
                 .doorPosition = {1450.0f, 570.0f},
                 .playerSpawnPosition = {100.0f, 600.0f},
                 .enemies = {{.spawnPosition = {800.0f, 600.0f},
                              .behavior = {.type = ENEMY_BEHAVIOR_PATROL,
                                           .config.patrol = {.left = 500.0f, .right = 1050.0f}},
                              .speed = 100.0f,
                              .jumpForce = 550.0f,
                              .walkRightTexturePath = "images/enemy/simple_enemy/enemy_walk_right_%d.png",
                              .walkLeftTexturePath = "images/enemy/simple_enemy/enemy_walk_left_%d.png",
                              .collisionOffsetRightX = 40.0f,
                              .collisionOffsetRightY = 0.0f,
                              .collisionRightWidth = 70.0f,
                              .collisionRightHeight = 128.0f,
                              .collisionOffsetLeftX = 20.0f,
                              .collisionOffsetLeftY = 0.0f,
                              .collisionLeftWidth = 70.0f,
                              .collisionLeftHeight = 128.0f}},
                 .enemyCount = 1,
                 .platforms = {{{300.0f, 620.0f}, 5}, {{850.0f, 350.0f}, 6}},
                 .platformCount = 2},

    [LEVEL_2] = {.backgroundPath = "images/world/dark_fantasy_background.png",
                 .groundTexturePath = "images/world/dark_fantasy_ground.png",
                 .groundTileTexturePath = "images/world/dark_fantasy_ground_tile.png",
                 .doorPosition = {1200.0f, 570.0f},
                 .playerSpawnPosition = {200.0f, 600.0f},
                 .enemies = {{.spawnPosition = {800.0f, 600.0f},
                              .behavior = {.type = ENEMY_BEHAVIOR_CHASE,
                                           .config.chase = {.detectionRange = 300.0f,
                                                            .loseTargetRange = 400.0f,
                                                            .patrolLeft = 300.0f,
                                                            .patrolRight = 1000.0f}},
                              .speed = 100.0f,
                              .jumpForce = 550.0f,
                              .walkRightTexturePath = "images/enemy/dark_fantasy_enemy/dark_enemy_walk_right_%d.png",
                              .walkLeftTexturePath = "images/enemy/dark_fantasy_enemy/dark_enemy_walk_left_%d.png",
                              .collisionOffsetRightX = 40.0f,
                              .collisionOffsetRightY = 0.0f,
                              .collisionRightWidth = 70.0f,
                              .collisionRightHeight = 128.0f,
                              .collisionOffsetLeftX = 20.0f,
                              .collisionOffsetLeftY = 0.0f,
                              .collisionLeftWidth = 70.0f,
                              .collisionLeftHeight = 128.0f}},
                 .enemyCount = 1,
                 .platforms = {{{300.0f, 620.0f}, 5}, {{850.0f, 350.0f}, 6}},
                 .platformCount = 2},

    [LEVEL_3] = {
        .backgroundPath = "images/world/fire_background.png",
        .groundTexturePath = "images/world/fire_ground.png",
        .groundTileTexturePath = "images/world/fire_ground_tile.png",
        .doorPosition = {1000.0f, 570.0f},
        .playerSpawnPosition = {300.0f, 600.0f},

        .enemies = {{.spawnPosition = {800.0f, 600.0f},
                     .behavior = {.type = ENEMY_BEHAVIOR_PATROL, .config.patrol = {.left = 500.0f, .right = 1050.0f}},
                     .speed = 100.0f,
                     .jumpForce = 550.0f,
                     .walkRightTexturePath = "images/enemy/fire_enemy/fire_enemy_walk_right_%d.png",
                     .walkLeftTexturePath = "images/enemy/fire_enemy/fire_enemy_walk_left_%d.png",
                     .collisionOffsetRightX = 40.0f,
                     .collisionOffsetRightY = 0.0f,
                     .collisionRightWidth = 70.0f,
                     .collisionRightHeight = 128.0f,
                     .collisionOffsetLeftX = 20.0f,
                     .collisionOffsetLeftY = 0.0f,
                     .collisionLeftWidth = 70.0f,
                     .collisionLeftHeight = 128.0f}},
        .enemyCount = 1,
        .platforms = {{{300.0f, 620.0f}, 5}, {{850.0f, 350.0f}, 6}},
        .platformCount = 2}};

void LevelInit(Level *level, LevelID levelID) {
    if (levelID < 0 || levelID >= LEVEL_COUNT) {
        return;
    }

    const LevelConfig *config = &levelConfigs[levelID];

    WorldInit(&level->world, config->backgroundPath, config->groundTexturePath, config->groundTileTexturePath);

    for (int i = 0; i < config->platformCount; i++) {
        WorldAddPlatform(&level->world, config->platforms[i].position, config->platforms[i].width);
    }

    DoorInit(&level->exitDoor, config->doorPosition);

    level->playerSpawnPosition = config->playerSpawnPosition;

    level->enemyCount = config->enemyCount;

    for (int i = 0; i < level->enemyCount; i++) {
        EnemyInit(&level->enemies[i], config->enemies[i]);
    }
}

LevelEvent LevelUpdate(Level *level, const Player *player, float deltaTime) {
    Rectangle bounds = player->collision.bounds;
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
        if (EnemyCheckCollision(&level->enemies[i], &player->collision)) {
            return LEVEL_EVENT_PLAYER_HIT;
        }
    }

    if (distance <= DOOR_ALIGNMENT_THRESHOLD && level->exitDoor.state == DOOR_OPEN) {
        return LEVEL_EVENT_EXIT_REACHED;
    }

    // Update enemies
    for (int i = 0; i < level->enemyCount; i++) {
        EnemyUpdate(&level->enemies[i], player, &level->world, deltaTime);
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
