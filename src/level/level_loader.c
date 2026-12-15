#include "level_loader.h"
#include <cjson/cJSON.h>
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

bool LevelConfigLoad(LevelConfig *config, const char *filePath) {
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
                   LoadDoorConfig(config, root) && LoadKeyConfig(config, root);

    cJSON_Delete(root);

    if (!success) {
        LevelConfigUnload(config);
        return false;
    }

    return true;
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
