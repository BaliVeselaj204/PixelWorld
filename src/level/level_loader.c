#include "level_loader.h"
#include "enemy/enemy.h"
#include "level/level.h"
#include "world/world.h"
#include <cjson/cJSON.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

static bool ReadJsonString(const cJSON *object, const char *fieldName, char **destination);
static char *CopyString(const char *source);
static bool ReadJsonVector2(const cJSON *object, const char *fieldName, Vector2 *destination);

static bool LoadLevelIdentity(LevelConfig *config, const cJSON *root);
static bool LoadPlayerConfig(LevelConfig *config, const cJSON *root);
static bool LoadWorldConfig(LevelConfig *config, const cJSON *root);
static bool LoadDoorConfig(LevelConfig *config, const cJSON *root);
static bool LoadKeyConfig(LevelConfig *config, const cJSON *root);
static bool LoadPlatformsConfig(LevelConfig *config, const cJSON *root);
static bool LoadDecorationsConfig(LevelConfig *config, const cJSON *root);
static bool LoadEnemiesConfig(LevelConfig *config, const cJSON *root);
static bool LoadEnemyBehavior(EnemyBehaviorConfig *config, const cJSON *enemy);
static bool LoadEnemyMovement(EnemyConfig *config, const cJSON *enemy);
static bool LoadEnemyCollision(EnemyConfig *config, const cJSON *enemy);
static bool LoadEnemyTextures(EnemyConfig *config, const cJSON *enemy);

bool LevelConfigLoad(LevelConfig *config, const char *filePath) {
    if (config == NULL || filePath == NULL) {
        return false;
    }

    *config = (LevelConfig){0};

    char *jsonText = LoadFileText(filePath);

    if (jsonText == NULL) {
        TraceLog(LOG_ERROR, "Could not load level file: %s", filePath);
        return false;
    }

    cJSON *root = cJSON_Parse(jsonText);
    UnloadFileText(jsonText);

    if (root == NULL) {
        TraceLog(LOG_ERROR, "Could not parse level file: %s", filePath);
        return false;
    }

    bool success = LoadLevelIdentity(config, root) && LoadPlayerConfig(config, root) && LoadWorldConfig(config, root) &&
                   LoadDoorConfig(config, root) && LoadKeyConfig(config, root) && LoadPlatformsConfig(config, root) &&
                   LoadDecorationsConfig(config, root) && LoadEnemiesConfig(config, root);

    cJSON_Delete(root);

    if (!success) {
        LevelConfigUnload(config);
        return false;
    }

    return true;
}

void LevelConfigUnload(LevelConfig *config) {
    if (config == NULL) {
        return;
    }

    free(config->id);
    free(config->backgroundPath);
    free(config->groundTexturePath);
    free(config->groundTileTexturePath);

    for (int i = 0; i < config->decorationCount; i++) {
        free(config->decorations[i].texturePath);
    }

    for (int i = 0; i < config->enemyCount; i++) {
        free(config->enemies[i].walkRightTexturePath);
        free(config->enemies[i].walkLeftTexturePath);
    }

    *config = (LevelConfig){0};
}

static bool LoadLevelIdentity(LevelConfig *config, const cJSON *root) {
    return ReadJsonString(root, "id", &config->id);
}

static bool LoadPlayerConfig(LevelConfig *config, const cJSON *root) {
    const cJSON *player = cJSON_GetObjectItemCaseSensitive(root, "player");

    if (!cJSON_IsObject(player) || !ReadJsonVector2(player, "spawn", &config->playerSpawnPosition)) {
        TraceLog(LOG_ERROR, "Invalid or missing player spawn position");
        free(config->id);
        config->id = NULL;
        return false;
    }
    return true;
}

static bool LoadWorldConfig(LevelConfig *config, const cJSON *root) {
    const cJSON *world = cJSON_GetObjectItemCaseSensitive(root, "world");

    if (!cJSON_IsObject(world) || !ReadJsonString(world, "background", &config->backgroundPath) ||
        !ReadJsonString(world, "ground", &config->groundTexturePath) ||
        !ReadJsonString(world, "groundTile", &config->groundTileTexturePath)) {

        TraceLog(LOG_ERROR, "Invalid or missing world configuration");
        return false;
    }

    return true;
}

static bool LoadDoorConfig(LevelConfig *config, const cJSON *root) {
    const cJSON *door = cJSON_GetObjectItemCaseSensitive(root, "door");

    if (!cJSON_IsObject(door) || !ReadJsonVector2(door, "position", &config->doorPosition)) {
        TraceLog(LOG_ERROR, "Invalid or missing door position");
        LevelConfigUnload(config);
        return false;
    }
    return true;
}

static bool LoadKeyConfig(LevelConfig *config, const cJSON *root) {
    const cJSON *key = cJSON_GetObjectItemCaseSensitive(root, "key");

    if (!cJSON_IsObject(key) || !ReadJsonVector2(key, "position", &config->keyPosition)) {
        TraceLog(LOG_ERROR, "Invalid or missing key position");
        LevelConfigUnload(config);
        return false;
    }

    return true;
}

static char *CopyString(const char *source) {
    if (source == NULL) {
        return NULL;
    }

    size_t length = strlen(source) + 1;

    char *copy = (char *)malloc(length);

    if (copy == NULL) {
        return NULL;
    }

    memcpy(copy, source, length);

    return copy;
}

static bool ReadJsonString(const cJSON *object, const char *fieldName, char **destination) {
    const cJSON *item = cJSON_GetObjectItemCaseSensitive(object, fieldName);

    if (!cJSON_IsString(item)) {
        return false;
    }

    *destination = CopyString(item->valuestring);

    return *destination != NULL;
}

static bool ReadJsonVector2(const cJSON *object, const char *fieldName, Vector2 *destination) {
    const cJSON *array = cJSON_GetObjectItemCaseSensitive(object, fieldName);

    if (!cJSON_IsArray(array) || cJSON_GetArraySize(array) != 2) {
        return false;
    }

    const cJSON *x = cJSON_GetArrayItem(array, 0);
    const cJSON *y = cJSON_GetArrayItem(array, 1);

    if (!cJSON_IsNumber(x) || !cJSON_IsNumber(y)) {
        return false;
    }

    destination->x = (float)x->valuedouble;
    destination->y = (float)y->valuedouble;

    return true;
}

static bool LoadPlatformsConfig(LevelConfig *config, const cJSON *root) {
    const cJSON *array = cJSON_GetObjectItemCaseSensitive(root, "platforms");

    if (!cJSON_IsArray(array)) {
        TraceLog(LOG_ERROR, "Invalid or missing platforms array");
        return false;
    }

    int count = cJSON_GetArraySize(array);

    if (count > MAX_GROUND_PLATFORMS) {
        TraceLog(LOG_ERROR, "Too many platforms in level");
        return false;
    }

    const cJSON *platform = NULL;

    cJSON_ArrayForEach(platform, array) {
        if (!cJSON_IsObject(platform)) {
            return false;
        }

        GroundPlatformConfig *currPlatform = &config->platforms[config->platformCount];

        const cJSON *width = cJSON_GetObjectItemCaseSensitive(platform, "width");

        if (!cJSON_IsNumber(width) || width->valuedouble < 1 || width->valuedouble > INT_MAX ||
            width->valuedouble != (int)width->valuedouble ||
            !ReadJsonVector2(platform, "position", &currPlatform->position)) {

            TraceLog(LOG_ERROR, "Invalid platform configuration");
            return false;
        }

        currPlatform->width = width->valueint;
        config->platformCount++;
    }

    return true;
}

static bool LoadDecorationsConfig(LevelConfig *config, const cJSON *root) {
    const cJSON *array = cJSON_GetObjectItemCaseSensitive(root, "decorations");

    if (!cJSON_IsArray(array)) {
        TraceLog(LOG_ERROR, "Invalid or missing decorations array");
        return false;
    }

    int count = cJSON_GetArraySize(array);

    if (count > MAX_DECORATIONS) {
        TraceLog(LOG_ERROR, "Too many decorations in level");
        return false;
    }

    const cJSON *decoration = NULL;

    cJSON_ArrayForEach(decoration, array) {
        if (!cJSON_IsObject(decoration)) {
            return false;
        }

        DecorationConfig *currDecoration = &config->decorations[config->decorationCount];

        if (!ReadJsonString(decoration, "texture", &currDecoration->texturePath) ||
            !ReadJsonVector2(decoration, "position", &currDecoration->position)) {

            TraceLog(LOG_ERROR, "Invalid decoration configuration");
            return false;
        }

        config->decorationCount++;
    }

    return true;
}

static bool LoadEnemiesConfig(LevelConfig *config, const cJSON *root) {
    const cJSON *array = cJSON_GetObjectItemCaseSensitive(root, "enemies");

    if (!cJSON_IsArray(array)) {
        TraceLog(LOG_ERROR, "Invalid or missing enemy array");
        return false;
    }

    int count = cJSON_GetArraySize(array);

    if (count > MAX_ENEMIES) {
        TraceLog(LOG_ERROR, "Too many enemies in level");
        return false;
    }

    const cJSON *enemy = NULL;

    cJSON_ArrayForEach(enemy, array) {
        if (!cJSON_IsObject(enemy)) {
            return false;
        }

        EnemyConfig *currEnemy = &config->enemies[config->enemyCount];

        if (!ReadJsonVector2(enemy, "spawn", &currEnemy->spawnPosition) ||
            !LoadEnemyBehavior(&currEnemy->behavior, enemy) || !LoadEnemyMovement(currEnemy, enemy) ||
            !LoadEnemyCollision(currEnemy, enemy) || !LoadEnemyTextures(currEnemy, enemy)) {
            TraceLog(LOG_ERROR, "Invalid enemy configuration");
            return false;
        }

        config->enemyCount++;
    }

    return true;
}

static bool LoadEnemyBehavior(EnemyBehaviorConfig *config, const cJSON *enemy) {
    const cJSON *behavior = cJSON_GetObjectItemCaseSensitive(enemy, "behavior");
    const cJSON *type = cJSON_GetObjectItemCaseSensitive(behavior, "type");

    if (!cJSON_IsObject(behavior) || !cJSON_IsString(type)) {
        TraceLog(LOG_ERROR, "Invalid enemy behavior configuration");
        return false;
    }

    if (strcmp(type->valuestring, "patrol") == 0) {
        config->type = ENEMY_BEHAVIOR_PATROL;
    } else if (strcmp(type->valuestring, "chase") == 0) {
        config->type = ENEMY_BEHAVIOR_CHASE;
    } else if (strcmp(type->valuestring, "ranged") == 0) {
        config->type = ENEMY_BEHAVIOR_RANGED;
    } else {
        TraceLog(LOG_ERROR, "Unknown enemy behavior type: %s", type->valuestring);
        return false;
    }

    // Load behavior-specific configuration.
    switch (config->type) {
    case ENEMY_BEHAVIOR_PATROL: {
        const cJSON *left = cJSON_GetObjectItemCaseSensitive(behavior, "left");
        const cJSON *right = cJSON_GetObjectItemCaseSensitive(behavior, "right");
        if (!cJSON_IsNumber(left) || !cJSON_IsNumber(right)) {
            TraceLog(LOG_ERROR, "Invalid enemy behavior configuration");
            return false;
        }
        config->config.patrol.left = (float)left->valuedouble;
        config->config.patrol.right = (float)right->valuedouble;

        if (config->config.patrol.left >= config->config.patrol.right) {
            TraceLog(LOG_ERROR, "Invalid patrol boundaries");
            return false;
        }

        break;
    }

    case ENEMY_BEHAVIOR_CHASE: {
        const cJSON *detectionRange = cJSON_GetObjectItemCaseSensitive(behavior, "detectionRange");
        const cJSON *loseTargetRange = cJSON_GetObjectItemCaseSensitive(behavior, "loseTargetRange");
        const cJSON *patrolRight = cJSON_GetObjectItemCaseSensitive(behavior, "patrolRight");
        const cJSON *patrolLeft = cJSON_GetObjectItemCaseSensitive(behavior, "patrolLeft");

        if (!cJSON_IsNumber(detectionRange) || !cJSON_IsNumber(loseTargetRange) || !cJSON_IsNumber(patrolRight) ||
            !cJSON_IsNumber(patrolLeft)) {
            TraceLog(LOG_ERROR, "Invalid enemy behavior configuration");
            return false;
        }
        config->config.chase.detectionRange = (float)detectionRange->valuedouble;
        config->config.chase.loseTargetRange = (float)loseTargetRange->valuedouble;
        config->config.chase.patrolRight = (float)patrolRight->valuedouble;
        config->config.chase.patrolLeft = (float)patrolLeft->valuedouble;
        break;
    }

    case ENEMY_BEHAVIOR_RANGED:
        // Future feature
        break;
    }

    return true;
}

static bool LoadEnemyMovement(EnemyConfig *config, const cJSON *enemy) {
    const cJSON *speed = cJSON_GetObjectItemCaseSensitive(enemy, "speed");

    const cJSON *jumpForce = cJSON_GetObjectItemCaseSensitive(enemy, "jumpForce");

    if (!cJSON_IsNumber(speed) || !cJSON_IsNumber(jumpForce)) {
        TraceLog(LOG_ERROR, "Invalid enemy movement configuration");
        return false;
    }

    config->speed = (float)speed->valuedouble;
    config->jumpForce = (float)jumpForce->valuedouble;

    if (config->speed <= 0.0f || config->jumpForce <= 0.0f) {
        TraceLog(LOG_ERROR, "Enemy speed and jump force must be positive");
        return false;
    }

    return true;
}

static bool LoadEnemyCollision(EnemyConfig *config, const cJSON *enemy) {
    const cJSON *collision = cJSON_GetObjectItemCaseSensitive(enemy, "collision");
    const cJSON *right = cJSON_GetObjectItemCaseSensitive(collision, "right");
    const cJSON *left = cJSON_GetObjectItemCaseSensitive(collision, "left");

    if (!cJSON_IsObject(collision) || !cJSON_IsObject(right) || !cJSON_IsObject(left)) {
        TraceLog(LOG_ERROR, "Invalid enemy collision configuration");
        return false;
    }

    // Right-facing hitbox
    const cJSON *rightOffsetX = cJSON_GetObjectItemCaseSensitive(right, "offsetX");
    const cJSON *rightOffsetY = cJSON_GetObjectItemCaseSensitive(right, "offsetY");
    const cJSON *rightWidth = cJSON_GetObjectItemCaseSensitive(right, "width");
    const cJSON *rightHeight = cJSON_GetObjectItemCaseSensitive(right, "height");

    // Left-facing hitbox
    const cJSON *leftOffsetX = cJSON_GetObjectItemCaseSensitive(left, "offsetX");
    const cJSON *leftOffsetY = cJSON_GetObjectItemCaseSensitive(left, "offsetY");
    const cJSON *leftWidth = cJSON_GetObjectItemCaseSensitive(left, "width");
    const cJSON *leftHeight = cJSON_GetObjectItemCaseSensitive(left, "height");

    if (!cJSON_IsNumber(rightOffsetX) || !cJSON_IsNumber(rightOffsetY) || !cJSON_IsNumber(rightWidth) ||
        !cJSON_IsNumber(rightHeight) || !cJSON_IsNumber(leftOffsetX) || !cJSON_IsNumber(leftOffsetY) ||
        !cJSON_IsNumber(leftWidth) || !cJSON_IsNumber(leftHeight)) {
        TraceLog(LOG_ERROR, "Invalid enemy collision values");
        return false;
    }

    config->collisionOffsetRightX = (float)rightOffsetX->valuedouble;
    config->collisionOffsetRightY = (float)rightOffsetY->valuedouble;
    config->collisionRightWidth = (float)rightWidth->valuedouble;
    config->collisionRightHeight = (float)rightHeight->valuedouble;

    config->collisionOffsetLeftX = (float)leftOffsetX->valuedouble;
    config->collisionOffsetLeftY = (float)leftOffsetY->valuedouble;
    config->collisionLeftWidth = (float)leftWidth->valuedouble;
    config->collisionLeftHeight = (float)leftHeight->valuedouble;

    if (config->collisionRightWidth <= 0.0f || config->collisionRightHeight <= 0.0f ||
        config->collisionLeftWidth <= 0.0f || config->collisionLeftHeight <= 0.0f) {
        TraceLog(LOG_ERROR, "Enemy collision dimensions must be positive");
        return false;
    }

    return true;
}

static bool LoadEnemyTextures(EnemyConfig *config, const cJSON *enemy) {
    const cJSON *textures = cJSON_GetObjectItemCaseSensitive(enemy, "textures");

    if (!cJSON_IsObject(textures)) {
        TraceLog(LOG_ERROR, "Invalid enemy texture configuration");
        return false;
    }

    if (!ReadJsonString(textures, "walkRight", &config->walkRightTexturePath) ||
        !ReadJsonString(textures, "walkLeft", &config->walkLeftTexturePath)) {
        TraceLog(LOG_ERROR, "Missing enemy animation texture paths");
        return false;
    }

    return true;
}
