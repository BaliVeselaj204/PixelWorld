#include "enemy/enemy.h"
#include "collision/collision.h"
#include "config/physics_config.h"
#include "raylib.h"

void EnemyInit(Enemy *enemy, EnemyConfig config) {
    for (int i = 0; i < ENEMY_ANIMATION_FRAMES; i++) {
        enemy->walkRight[i] = LoadTexture(TextFormat("images/enemy/enemy_walk_right_%d.png", i + 1));
        enemy->walkLeft[i] = LoadTexture(TextFormat("images/enemy/enemy_walk_left_%d.png", i + 1));
    }

    enemy->position = config.spawnPosition;
    enemy->collision.bounds = (Rectangle){enemy->position.x + ENEMY_COLLISION_OFFSET_X, enemy->position.y,
                                          ENEMY_COLLISION_WIDTH, (float)enemy->walkRight[0].height};
    enemy->collision.previousBounds = enemy->collision.bounds;

    enemy->jumpForce = 550.0f;
    enemy->speed = 100.0f;
    enemy->onGround = true;
    enemy->velocity = (Vector2){100.0f, 0.0f};
    enemy->patrolLeft = config.patrolLeft;
    enemy->patrolRight = config.patrolRight;
    enemy->currentFrame = 0;
    enemy->frameTimer = 0.0f;
    enemy->frameSpeed = 0.15f;
    enemy->facingRight = true;
}

static bool EnemyCanJump(const Enemy *enemy, const World *world) {
    float detectionDistance = enemy->collision.bounds.height / 3.0f;

    Rectangle detectionBounds = {enemy->facingRight ? enemy->collision.bounds.x + enemy->collision.bounds.width
                                                    : enemy->collision.bounds.x - detectionDistance,
                                 enemy->collision.bounds.y, detectionDistance, enemy->collision.bounds.height};

    float maxJumpHeight = (enemy->jumpForce * enemy->jumpForce) / (2.0f * GRAVITY);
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

void EnemyUpdate(Enemy *enemy, const World *world, float deltaTime) {
    // 1. Save collision bounds from the previous frame.
    enemy->collision.previousBounds = enemy->collision.bounds;

    // 2. Apply gravity.
    enemy->velocity.y += GRAVITY * deltaTime;

    // 3. Handle patrol direction.
    if (enemy->position.x <= enemy->patrolLeft) {
        enemy->velocity.x = 100.0f;
        enemy->facingRight = true;
    }

    if (enemy->position.x >= enemy->patrolRight) {
        enemy->velocity.x = -100.0f;
        enemy->facingRight = false;
    }

    // 4. Horizontal movement.
    enemy->position.x += enemy->velocity.x * deltaTime;

    enemy->collision.bounds.x = enemy->position.x + ENEMY_COLLISION_OFFSET_X;

    // 5. Horizontal collision resolution.
    Rectangle collisionSurface;

    if (WorldCheckCollision(world, &enemy->collision, &collisionSurface)) {

        if (enemy->onGround) {
            if (EnemyCanJump(enemy, world)) {
                // Jump over the obstacle.
                enemy->velocity.y = -enemy->jumpForce;
                enemy->onGround = false;
            } else {
                // Obstacle cannot be jumped over.
                enemy->velocity.x = -enemy->velocity.x;
                enemy->facingRight = !enemy->facingRight;
            }
        }
    }

    // 5. Vertical movement.
    enemy->position.y += enemy->velocity.y * deltaTime;

    enemy->collision.bounds.y = enemy->position.y;

    if (WorldCheckCollision(world, &enemy->collision, &collisionSurface)) {
        float previousBottom = enemy->collision.previousBounds.y + enemy->collision.previousBounds.height;

        float previousTop = enemy->collision.previousBounds.y;

        float surfaceBottom = collisionSurface.y + collisionSurface.height;

        // Landing on a platform.
        if (enemy->velocity.y > 0.0f && previousBottom <= collisionSurface.y) {

            enemy->position.y = collisionSurface.y - enemy->collision.bounds.height;

            enemy->velocity.y = 0.0f;
            enemy->onGround = true;
        }
        // Hitting the underside of a platform.
        else if (enemy->velocity.y < 0.0f && previousTop >= surfaceBottom) {

            enemy->position.y = surfaceBottom;
            enemy->velocity.y = 0.0f;
        }

        enemy->collision.bounds.y = enemy->position.y;
    } else {
        enemy->onGround = false;
    }

    // 7. Update animation.
    enemy->frameTimer += deltaTime;

    if (enemy->frameTimer >= enemy->frameSpeed) {
        enemy->frameTimer -= enemy->frameSpeed;
        enemy->currentFrame = (enemy->currentFrame + 1) % ENEMY_ANIMATION_FRAMES;
    }
}

void EnemyDraw(Enemy *enemy) {
    if (enemy->facingRight) {
        DrawTextureV(enemy->walkRight[enemy->currentFrame], enemy->position, WHITE);
    } else {
        DrawTextureV(enemy->walkLeft[enemy->currentFrame], enemy->position, WHITE);
    }
    // DrawRectangleLinesEx(enemy->collision.bounds, 2.0f, GREEN);
}

void EnemyUnload(Enemy *enemy) {
    for (int i = 0; i < ENEMY_ANIMATION_FRAMES; i++) {
        UnloadTexture(enemy->walkRight[i]);
        UnloadTexture(enemy->walkLeft[i]);
    }
}

bool EnemyCheckCollision(const Enemy *enemy, const CollisionObject *object) {
    return CollisionCheck(&enemy->collision, object);
}
