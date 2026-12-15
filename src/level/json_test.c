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

    for (int i = 0; i < config.platformCount; i++) {
        TraceLog(LOG_INFO, "Platform %d: position (%.1f, %.1f), width %d", i, config.platforms[i].position.x,
                 config.platforms[i].position.y, config.platforms[i].width);
    }

    for (int i = 0; i < config.platformCount; i++) {
        TraceLog(LOG_INFO, "Decoration %d: position (%.1f, %.1f), texture_path: %s", i,
                 config.decorations[i].position.x, config.decorations[i].position.y, config.decorations[i].texturePath);
    }

    for (int i = 0; i < config.enemyCount; i++) {
        EnemyConfig *enemy = &config.enemies[i];

        TraceLog(LOG_INFO, "Enemy %d: spawn (%.1f, %.1f)", i, enemy->spawnPosition.x, enemy->spawnPosition.y);

        TraceLog(LOG_INFO, "  Walk right texture format: %s", enemy->walkRightTexturePath);
        TraceLog(LOG_INFO, "  Walk left texture format: %s", enemy->walkLeftTexturePath);

        TraceLog(LOG_INFO, "  Movement: Speed: %.1f | Jump force: %.1f", enemy->speed, enemy->jumpForce);

        TraceLog(LOG_INFO, "  Collision RIGHT: offset (%.1f, %.1f), size (%.1f, %.1f)", enemy->collisionOffsetRightX,
                 enemy->collisionOffsetRightY, enemy->collisionRightWidth, enemy->collisionRightHeight);

        TraceLog(LOG_INFO, "  Collision LEFT: offset (%.1f, %.1f), size (%.1f, %.1f)", enemy->collisionOffsetLeftX,
                 enemy->collisionOffsetLeftY, enemy->collisionLeftWidth, enemy->collisionLeftHeight);

        switch (enemy->behavior.type) {
        case ENEMY_BEHAVIOR_PATROL:
            TraceLog(LOG_INFO, "  Behavior: PATROL | Left: %.1f | Right: %.1f", enemy->behavior.config.patrol.left,
                     enemy->behavior.config.patrol.right);
            break;

        case ENEMY_BEHAVIOR_CHASE:
            TraceLog(LOG_INFO, "  Behavior: CHASE | Detection: %.1f | Lose target: %.1f | Patrol: %.1f - %.1f",
                     enemy->behavior.config.chase.detectionRange, enemy->behavior.config.chase.loseTargetRange,
                     enemy->behavior.config.chase.patrolLeft, enemy->behavior.config.chase.patrolRight);
            break;

        case ENEMY_BEHAVIOR_RANGED:
            TraceLog(LOG_INFO, "  Behavior: RANGED");
            break;
        }
    }

    free(config.id);
    free(config.backgroundPath);
    free(config.groundTexturePath);
    free(config.groundTileTexturePath);
}
