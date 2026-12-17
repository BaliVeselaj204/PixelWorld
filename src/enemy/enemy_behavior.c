#include "enemy_behavior.h"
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

    const float horizontalVelocity = (enemy->facingRight ? 1.0f : -1.0f) * enemy->config.speed;

    if (fabsf(horizontalVelocity) < 0.001f) {
        return false;
    }

    // fabsf so this works whether jumpForce is stored as +N or -N.
    const float jumpForce = fabsf(enemy->config.jumpForce);
    const float maxJumpHeight = (jumpForce * jumpForce) / (2.0f * GRAVITY);

    const float halfWidth = bounds.width * 0.5f;
    const float enemyBottom = bounds.y + bounds.height;

    // Work in terms of the enemy's center so left/right movement is symmetric.
    const float centerX = bounds.x + halfWidth;
    const float nextCenterX = centerX + horizontalVelocity * deltaTime;

    for (int i = 0; i < world->platformCount; i++) {
        const GroundPlatform *platform = &world->platforms[i];

        if (platform->tileCount <= 0) {
            continue;
        }

        // Treat all adjacent tiles as one platform.
        // (Assumes tiles are stored left to right.)
        const Rectangle firstTile = platform->tiles[0].bounds;
        const Rectangle lastTile = platform->tiles[platform->tileCount - 1].bounds;

        const float platformLeft = firstTile.x;
        const float platformRight = lastTile.x + lastTile.width;
        const float platformTop = firstTile.y;
        const float platformWidth = platformRight - platformLeft;

        // Only consider platforms above the enemy that are within jump reach.
        // This also skips the platform the enemy is currently standing on.
        const float heightDifference = enemyBottom - platformTop;

        if (heightDifference <= JUMP_MIN_STEP_HEIGHT || heightDifference >= maxJumpHeight - JUMP_APEX_MARGIN) {
            continue;
        }

        // Time until the enemy's feet come back down to the platform height
        // (the later root of the jump arc).
        const float discriminant = jumpForce * jumpForce - 2.0f * GRAVITY * heightDifference;

        if (discriminant <= 0.0f) {
            continue;
        }

        const float landingTime = (jumpForce + sqrtf(discriminant)) / GRAVITY;

        // Predict horizontal movement until landing.
        const float horizontalDistance = horizontalVelocity * landingTime;

        // Landing only needs `margin` pixels of the body over the platform.
        // Don't let the margin consume most of a narrow platform.
        const float margin = fminf(JUMP_LANDING_MARGIN, platformWidth * 0.25f);

        // Range of takeoff centers whose landing overlaps the platform by at
        // least `margin` pixels. The center can be up to half a body width
        // outside the platform edges and still overlap it.
        const float earliestTakeoffX = platformLeft + margin - halfWidth - horizontalDistance;
        const float latestTakeoffX = platformRight - margin + halfWidth - horizontalDistance;

        if (horizontalVelocity > 0.0f) {
            // Moving right: we enter the window at its left end. Jump as soon
            // as the next step reaches it, as long as we haven't passed it.
            if (centerX <= latestTakeoffX && nextCenterX >= earliestTakeoffX) {
                return true;
            }
        } else {
            // Moving left: we enter the window at its right end.
            if (centerX >= earliestTakeoffX && nextCenterX <= latestTakeoffX) {
                return true;
            }
        }
    }

    return false;
}

static EnemyAction EnemyTryJump(const Enemy *enemy, const World *world, float deltaTime) {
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
    } else if (fabsf(enemy->velocity.x) < 0.001f) {
        // Between the patrol edges but not moving (spawned standing still, or
        // coming back from a chase). Without this the enemy would stand still
        // forever, and jump prediction needs a non-zero velocity.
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
    float distance = sqrtf(dx * dx + dy * dy);

    // 1. Detect or lose the player.
    if (!enemy->isChasing) {
        if (distance <= enemy->config.behavior.config.chase.detectionRange) {
            enemy->isChasing = true;
        } else {
            EnemyPatrolMovement(enemy, enemy->config.behavior.config.chase.patrolLeft,
                                enemy->config.behavior.config.chase.patrolRight);
            return EnemyTryJump(enemy, world, deltaTime);
        }
    }

    if (distance > enemy->config.behavior.config.chase.loseTargetRange) {
        enemy->isChasing = false;
        EnemyPatrolMovement(enemy, enemy->config.behavior.config.chase.patrolLeft,
                            enemy->config.behavior.config.chase.patrolRight);
        return EnemyTryJump(enemy, world, deltaTime);
    }

    // 2. Determine horizontal direction.
    bool verticallyAligned = fabsf(dy) <= ENEMY_CLIMB_THRESHOLD;
    bool playerIsAbove = dy < -ENEMY_CLIMB_THRESHOLD;
    bool shouldJump = playerIsAbove || verticallyAligned;

    int directionX = 0;

    if (!enemy->onGround && enemy->velocity.y < 0.0f) {
        // Commit to horizontal direction ONLY while rising from a jump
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

        if (blockedByWall && !EnemyCanJump(enemy, world, deltaTime)) {
            enemy->facingRight = !enemy->facingRight;
        }

        directionX = enemy->facingRight ? 1 : -1;
    }

    // 3. Apply horizontal movement.
    enemy->velocity.x = directionX * enemy->config.speed;
    if (directionX != 0) {
        enemy->facingRight = directionX > 0;
    }

    // 4. Jump if climbing toward a higher player or clearing an obstacle while moving.
    if (enemy->onGround && shouldJump && directionX != 0) {
        if (EnemyCanJump(enemy, world, deltaTime)) {
            return ENEMY_ACTION_JUMP;
        }
    }

    return ENEMY_ACTION_NONE;
}
