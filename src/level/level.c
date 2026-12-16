#include "level/level.h"
#include "door/door.h"
#include "key/key.h"
#include "level/level_loader.h"
#include "player/player.h"
#include "raylib.h"
#include <math.h>

// static const LevelConfig levelConfigs[LEVEL_COUNT] = {
//     [LEVEL_1] = {.backgroundPath = "images/world/simple_background.png",
//                  .decorations = {{"images/decorations/buildings/house.png", {1300.0f, 400.0f}}},
//                  .decorationCount = 1,
//                  .groundTexturePath = "images/world/simple_ground.png",
//                  .groundTileTexturePath = "images/world/ground_tile.png",
//                  .doorPosition = {1412.0f, 565.0f},
//                  .keyPosition = {700, 150},
//                  .playerSpawnPosition = {30.0f, 600.0f},
//                  .enemies = {{.spawnPosition = {1450.0f, 600.0f},
//                               .behavior = {.type = ENEMY_BEHAVIOR_PATROL,
//                                            .config.patrol = {.left = 0.0f, .right = 1450.0f}},
//                               .speed = 100.0f,
//                               .jumpForce = 550.0f,
//                               .walkRightTexturePath = "images/enemy/simple_enemy/enemy_walk_right_%d.png",
//                               .walkLeftTexturePath = "images/enemy/simple_enemy/enemy_walk_left_%d.png",
//                               .collisionOffsetRightX = 40.0f,
//                               .collisionOffsetRightY = 0.0f,
//                               .collisionRightWidth = 70.0f,
//                               .collisionRightHeight = 128.0f,
//                               .collisionOffsetLeftX = 20.0f,
//                               .collisionOffsetLeftY = 0.0f,
//                               .collisionLeftWidth = 70.0f,
//                               .collisionLeftHeight = 128.0f},
//                              {.spawnPosition = {500.0f, 600.0f},
//                               .behavior = {.type = ENEMY_BEHAVIOR_PATROL,
//                                            .config.patrol = {.left = 450.0f, .right = 1000.0f}},
//                               .speed = 120.0f,
//                               .jumpForce = 300.0f,
//                               .walkRightTexturePath = "images/enemy/simple_enemy/enemy_walk_right_%d.png",
//                               .walkLeftTexturePath = "images/enemy/simple_enemy/enemy_walk_left_%d.png",
//                               .collisionOffsetRightX = 40.0f,
//                               .collisionOffsetRightY = 0.0f,
//                               .collisionRightWidth = 70.0f,
//                               .collisionRightHeight = 128.0f,
//                               .collisionOffsetLeftX = 20.0f,
//                               .collisionOffsetLeftY = 0.0f,
//                               .collisionLeftWidth = 70.0f,
//                               .collisionLeftHeight = 128.0f}},
//                  .enemyCount = 2,
//                  .platforms = {{{250.0f, 620.0f}, 3},
//                                {{400.0f, 520.0f}, 2},
//                                {{0.0f, 400.0f}, 5},
//                                {{425.0f, 300.0f}, 3},
//                                {{620.0f, 200.0f}, 3},
//                                {{800.0f, 300.0f}, 2},
//                                {{900.0f, 400.0f}, 2},
//                                {{1000.0f, 500.0f}, 2},
//                                {{1235.0f, 620.0f}, 2}},
//                  .platformCount = 9},
//
//     [LEVEL_2] = {.backgroundPath = "images/world/dark_fantasy_background.png",
//                  .groundTexturePath = "images/world/dark_fantasy_ground.png",
//                  .groundTileTexturePath = "images/world/dark_fantasy_ground_tile.png",
//                  .doorPosition = {1200.0f, 570.0f},
//                  .playerSpawnPosition = {200.0f, 600.0f},
//                  .enemies = {{.spawnPosition = {800.0f, 600.0f},
//                               .behavior = {.type = ENEMY_BEHAVIOR_CHASE,
//                                            .config.chase = {.detectionRange = 300.0f,
//                                                             .loseTargetRange = 400.0f,
//                                                             .patrolLeft = 300.0f,
//                                                             .patrolRight = 1000.0f}},
//                               .speed = 100.0f,
//                               .jumpForce = 550.0f,
//                               .walkRightTexturePath = "images/enemy/dark_fantasy_enemy/dark_enemy_walk_right_%d.png",
//                               .walkLeftTexturePath = "images/enemy/dark_fantasy_enemy/dark_enemy_walk_left_%d.png",
//                               .collisionOffsetRightX = 40.0f,
//                               .collisionOffsetRightY = 0.0f,
//                               .collisionRightWidth = 70.0f,
//                               .collisionRightHeight = 128.0f,
//                               .collisionOffsetLeftX = 20.0f,
//                               .collisionOffsetLeftY = 0.0f,
//                               .collisionLeftWidth = 70.0f,
//                               .collisionLeftHeight = 128.0f}},
//                  .enemyCount = 1,
//                  .platforms = {{{300.0f, 620.0f}, 5}, {{850.0f, 350.0f}, 6}},
//                  .platformCount = 2},
//
//     [LEVEL_3] = {
//         .backgroundPath = "images/world/fire_background.png",
//         .groundTexturePath = "images/world/fire_ground.png",
//         .groundTileTexturePath = "images/world/fire_ground_tile.png",
//         .doorPosition = {1000.0f, 570.0f},
//         .playerSpawnPosition = {300.0f, 600.0f},
//
//         .enemies = {{.spawnPosition = {800.0f, 600.0f},
//                      .behavior = {.type = ENEMY_BEHAVIOR_PATROL, .config.patrol = {.left = 500.0f, .right =
//                      1050.0f}}, .speed = 100.0f, .jumpForce = 550.0f, .walkRightTexturePath =
//                      "images/enemy/fire_enemy/fire_enemy_walk_right_%d.png", .walkLeftTexturePath =
//                      "images/enemy/fire_enemy/fire_enemy_walk_left_%d.png", .collisionOffsetRightX = 40.0f,
//                      .collisionOffsetRightY = 0.0f,
//                      .collisionRightWidth = 70.0f,
//                      .collisionRightHeight = 128.0f,
//                      .collisionOffsetLeftX = 20.0f,
//                      .collisionOffsetLeftY = 0.0f,
//                      .collisionLeftWidth = 70.0f,
//                      .collisionLeftHeight = 128.0f}},
//         .enemyCount = 1,
//         .platforms = {{{300.0f, 620.0f}, 5}, {{850.0f, 350.0f}, 6}},
//         .platformCount = 2}};

bool LevelInit(Level *level, const char *filePath) {
    LevelConfig config = {0};

    if (!LevelConfigLoad(&config, filePath)) {
        TraceLog(LOG_ERROR, "Failed to load level: %s", filePath);
        return false;
    }

    WorldInit(&level->world, config.backgroundPath, config.groundTexturePath, config.groundTileTexturePath);

    for (int i = 0; i < config.platformCount; i++) {
        WorldAddPlatform(&level->world, config.platforms[i].position, config.platforms[i].width);
    }

    for (int i = 0; i < config.decorationCount; i++) {
        WorldAddDecoration(&level->world, config.decorations[i].texturePath, config.decorations[i].position);
    }

    DoorInit(&level->exitDoor, config.doorPosition);
    KeyInit(&level->key, config.keyPosition);

    level->playerSpawnPosition = config.playerSpawnPosition;

    level->enemyCount = config.enemyCount;

    for (int i = 0; i < level->enemyCount; i++) {
        EnemyInit(&level->enemies[i], config.enemies[i]);
    }

    LevelConfigUnload(&config);

    return true;
}

LevelEvent LevelUpdate(Level *level, Player *player, float deltaTime) {
    Rectangle bounds = player->collision.bounds;
    float playerCenterX = bounds.x + bounds.width / 2.0f;
    float doorCenterX = level->exitDoor.bounds.x + level->exitDoor.bounds.width / 2.0f;
    float playerCenterY = bounds.y + bounds.height / 2.0f;
    float doorCenterY = level->exitDoor.bounds.y + level->exitDoor.bounds.height / 2.0f;

    float verticalDistance = fabsf(playerCenterY - doorCenterY);
    float distance = fabsf(playerCenterX - doorCenterX);

    KeyUpdate(&level->key, deltaTime);
    if (!level->key.collected && CollisionCheck(&player->collision, &level->key.collision)) {
        level->key.collected = true;
        player->hasKey = true;
    }

    if (distance <= DOOR_ALIGNMENT_THRESHOLD && verticalDistance <= DOOR_VERTICAL_THRESHOLD && player->hasKey) {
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

    if (distance <= DOOR_ALIGNMENT_THRESHOLD && player->hasKey && level->exitDoor.state == DOOR_OPEN) {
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
    KeyDraw(&level->key);

    // Draw enemies
    for (int i = 0; i < level->enemyCount; i++) {
        EnemyDraw(&level->enemies[i]);
    }
}

void LevelUnload(Level *level) {
    WorldUnload(&level->world);
    DoorUnload(&level->exitDoor);
    KeyUnload(&level->key);

    // Unload enemies
    for (int i = 0; i < level->enemyCount; i++) {
        EnemyUnload(&level->enemies[i]);
    }
}
