#include "enemy_behavior.h"
#include "config/layout.h"
#include "config/physics_config.h"
#include <math.h>
#include <stdlib.h>

static EnemyAction EnemyPatrol(Enemy *enemy, const World *world, float deltaTime);
static EnemyAction EnemyChase(Enemy *enemy, const Player *player, const World *world, float deltaTime);
static bool EnemyCanJump(const Enemy *enemy, const World *world, float deltaTime);

EnemyAction EnemyBehaviorUpdate(Enemy *enemy, const Player *player, const World *world, float deltaTime) {
    switch (enemy->config.behavior.type) {
    case ENEMY_BEHAVIOR_PATROL:
        return EnemyPatrol(enemy, world, deltaTime);

    case ENEMY_BEHAVIOR_CHASE:
        return EnemyChase(enemy, player, world, deltaTime);

    case ENEMY_BEHAVIOR_RANGED:
        // Coming later.
        break;
    }

    return ENEMY_ACTION_NONE;
}

static bool EnemyCanJump(const Enemy *enemy, const World *world, float deltaTime) {
    const Rectangle bounds = enemy->collision.bounds;

    const float horizontalVelocity = enemy->velocity.x;
    const float jumpForce = fabsf(enemy->config.jumpForce);

    if (fabsf(horizontalVelocity) < 0.001f || jumpForce <= 0.0f) {
        return false;
    }

    const float maxJumpHeight = (jumpForce * jumpForce) / (2.0f * GRAVITY);

    const float halfWidth = bounds.width * 0.5f;
    const float centerX = bounds.x + halfWidth;
    const float nextCenterX = centerX + horizontalVelocity * deltaTime;
    const float enemyBottom = bounds.y + bounds.height;

    for (int i = 0; i < world->platformCount; i++) {
        const GroundPlatform *platform = &world->platforms[i];

        if (platform->tileCount <= 0) {
            continue;
        }

        const Rectangle firstTile = platform->tiles[0].bounds;
        const Rectangle lastTile = platform->tiles[platform->tileCount - 1].bounds;

        const float platformLeft = firstTile.x;
        const float platformRight = lastTile.x + lastTile.width;
        const float platformTop = firstTile.y;
        const float platformWidth = platformRight - platformLeft;

        const float heightDifference = enemyBottom - platformTop;

        if (heightDifference <= JUMP_MIN_STEP_HEIGHT || heightDifference > maxJumpHeight) {
            continue;
        }

        // Calculate descending landing time.
        const float discriminant = jumpForce * jumpForce - 2.0f * GRAVITY * heightDifference;

        if (discriminant < 0.0f) {
            continue;
        }

        const float landingTime = (jumpForce + sqrtf(discriminant)) / GRAVITY;

        // Predict actual horizontal travel.
        const float horizontalDistance = horizontalVelocity * landingTime;

        const float margin = fminf(JUMP_LANDING_MARGIN, platformWidth * 0.25f);

        // Valid horizontal takeoff range.
        const float earliestTakeoffX = platformLeft + margin - halfWidth - horizontalDistance;

        const float latestTakeoffX = platformRight - margin + halfWidth - horizontalDistance;

        // Jump at the latest possible takeoff position.
        if (horizontalVelocity > 0) {
            if (centerX <= latestTakeoffX && nextCenterX >= earliestTakeoffX) {
                return true;
            }
        } else {
            if (centerX >= earliestTakeoffX && nextCenterX <= latestTakeoffX) {
                return true;
            }
        }
    }

    return false;
}

static EnemyAction EnemyTryJump(Enemy *enemy, const World *world, float deltaTime) {
    if (enemy->onGround && EnemyCanJump(enemy, world, deltaTime)) {
        return ENEMY_ACTION_JUMP;
    }

    return ENEMY_ACTION_NONE;
}

static void EnemyPatrolMovement(Enemy *enemy, float left, float right) {
    // Handle patrol direction.
    if (enemy->position.x <= left) {
        enemy->velocity.x = enemy->config.speed;
        enemy->facingRight = true;
    } else if (enemy->position.x >= right) {
        enemy->velocity.x = -enemy->config.speed;
        enemy->facingRight = false;
    } else if (enemy->onGround) {
        enemy->velocity.x = enemy->facingRight ? enemy->config.speed : -enemy->config.speed;
    }
}

static EnemyAction EnemyPatrol(Enemy *enemy, const World *world, float deltaTime) {
    EnemyPatrolMovement(enemy, enemy->config.behavior.config.patrol.left, enemy->config.behavior.config.patrol.right);
    return EnemyTryJump(enemy, world, deltaTime);
}

static EnemyAction EnemyChase(Enemy *enemy, const Player *player, const World *world, float deltaTime) {
    float dx = player->position.x - enemy->position.x;
    float dy = player->position.y - enemy->position.y;
    float distanceSquared = dx * dx + dy * dy;

    float detectionRange = enemy->config.behavior.config.chase.detectionRange;
    float loseTargetRange = enemy->config.behavior.config.chase.loseTargetRange;

    // 1. Detect or lose the player.
    if (!enemy->isChasing) {
        if (distanceSquared <= detectionRange * detectionRange) {
            enemy->isChasing = true;
        } else {
            EnemyPatrolMovement(enemy, enemy->config.behavior.config.chase.patrolLeft,
                                enemy->config.behavior.config.chase.patrolRight);
            return EnemyTryJump(enemy, world, deltaTime);
        }
    }

    if (distanceSquared > loseTargetRange * loseTargetRange) {
        enemy->isChasing = false;
        EnemyPatrolMovement(enemy, enemy->config.behavior.config.chase.patrolLeft,
                            enemy->config.behavior.config.chase.patrolRight);
        return EnemyTryJump(enemy, world, deltaTime);
    }

    // 2. Determine horizontal direction.
    bool verticallyAligned = fabsf(dy) <= ENEMY_CLIMB_THRESHOLD;
    bool playerIsAbove = dy < -ENEMY_CLIMB_THRESHOLD;

    int directionX = 0;

    if (!enemy->onGround) {
        directionX = enemy->facingRight ? 1 : -1;
    } else if (verticallyAligned) {
        // Same vertical level: chase directly and stop when close
        if (dx > ENEMY_STOP_THRESHOLD) {
            directionX = 1;
        } else if (dx < -ENEMY_STOP_THRESHOLD) {
            directionX = -1;
        }
    } else {
        // Player is above or below (grounded OR falling down a ledge):
        bool blockedByWall = enemy->onGround && enemy->hitWall;
        if (dx > ENEMY_VERTICAL_SEARCH_RANGE) {
            enemy->facingRight = true;
        } else if (dx < -ENEMY_VERTICAL_SEARCH_RANGE) {
            enemy->facingRight = false;
        }

        if (blockedByWall) {
            if (dx > 0.0f) {
                enemy->facingRight = true;
            } else if (dx < 0.0f) {
                enemy->facingRight = false;
            }
        }

        directionX = enemy->facingRight ? 1 : -1;
    }

    if (enemy->position.x <= ENEMY_WORLD_LEFT) {
        enemy->facingRight = true;
        directionX = 1;
    } else if (enemy->position.x >= ENEMY_WORLD_RIGHT) {
        enemy->facingRight = false;
        directionX = -1;
    }

    // 3. Apply horizontal movement.
    enemy->velocity.x = directionX * enemy->config.speed;
    if (directionX != 0) {
        enemy->facingRight = directionX > 0;
    }

    // 4. Jump if climbing toward a higher player or clearing an obstacle while moving.
    bool shouldJump = playerIsAbove || verticallyAligned;
    bool blockedByObstacle = enemy->onGround && enemy->hitWall;
    bool wantsToJump = shouldJump || blockedByObstacle;

    if (enemy->onGround && wantsToJump && directionX != 0) {
        if (EnemyCanJump(enemy, world, deltaTime)) {
            return ENEMY_ACTION_JUMP;
        }
    }

    return ENEMY_ACTION_NONE;
}
