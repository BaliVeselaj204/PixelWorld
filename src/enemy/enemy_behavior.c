#include "enemy_behavior.h"
#include "config/physics_config.h"

static EnemyAction EnemyPatrol(Enemy *enemy, const World *world);
static void EnemyChase(Enemy *enemy, const Player *player, const World *world, float deltaTime);
static void EnemyRanged(Enemy *enemy, const Player *player, const World *world, float deltaTime);
static bool EnemyCanJump(const Enemy *enemy, const World *world);

EnemyAction EnemyBehaviorUpdate(Enemy *enemy, const Player *player, const World *world, float deltaTime) {
    switch (enemy->config.behavior.type) {
    case ENEMY_BEHAVIOR_PATROL:
        return EnemyPatrol(enemy, world);

    case ENEMY_BEHAVIOR_CHASE:
        // Coming later.
        break;

    case ENEMY_BEHAVIOR_RANGED:
        // Coming later.
        break;
    }

    return ENEMY_ACTION_NONE;
}

static bool EnemyCanJump(const Enemy *enemy, const World *world) {
    float detectionDistance = enemy->collision.bounds.height / 3.0f;

    Rectangle detectionBounds = {enemy->facingRight ? enemy->collision.bounds.x + enemy->collision.bounds.width
                                                    : enemy->collision.bounds.x - detectionDistance,
                                 enemy->collision.bounds.y, detectionDistance, enemy->collision.bounds.height};

    float maxJumpHeight = (enemy->config.jumpForce * enemy->config.jumpForce) / (2.0f * GRAVITY);
    float enemyBottom = enemy->collision.bounds.y + enemy->collision.bounds.height;

    for (int i = 0; i < world->platformCount; i++) {
        const GroundPlatform *platform = &world->platforms[i];

        for (int j = 0; j < platform->tileCount; j++) {
            Rectangle tileBounds = platform->tiles[j].bounds;
            if (CheckCollisionRecs(detectionBounds, tileBounds)) {
                float platformTop = tileBounds.y;
                float heightDifference = enemyBottom - platformTop;

                if (heightDifference > 0.0f && heightDifference <= maxJumpHeight) {
                    return true;
                }
            }
        }
    }
    return false;
}

static EnemyAction EnemyPatrol(Enemy *enemy, const World *world) {
    // Handle patrol direction.
    if (enemy->position.x <= enemy->config.behavior.config.patrol.left) {
        enemy->velocity.x = enemy->config.speed;
        enemy->facingRight = true;
    }

    if (enemy->position.x >= enemy->config.behavior.config.patrol.right) {
        enemy->velocity.x = -enemy->config.speed;
        enemy->facingRight = false;
    }

    // Decide whether to jump.
    if (enemy->onGround && EnemyCanJump(enemy, world)) {
        return ENEMY_ACTION_JUMP;
    }

    return ENEMY_ACTION_NONE;
}
