#include "level/json_test.h"
#include "level/level_loader.h"

#include <stdlib.h>

void JSONTest(void) {
    LevelConfig config = {0};

    if (!LevelConfigLoad(&config, "levels/test.json")) {
        TraceLog(LOG_ERROR, "Level configuration loading failed!");
        return;
    }

    TraceLog(LOG_INFO, "Loaded level: %s", config.id);
    TraceLog(LOG_INFO, "Player spawn: %.1f, %.1f", config.playerSpawnPosition.x, config.playerSpawnPosition.y);
    TraceLog(LOG_INFO, "Background: %s", config.backgroundPath);
    TraceLog(LOG_INFO, "Ground: %s", config.groundTexturePath);
    TraceLog(LOG_INFO, "Ground tile: %s", config.groundTileTexturePath);

    free(config.id);
    free(config.backgroundPath);
    free(config.groundTexturePath);
    free(config.groundTileTexturePath);
}
