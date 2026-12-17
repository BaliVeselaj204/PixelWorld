#include "enemy_physics.h"
#include "config/physics_config.h"

void EnemyPhysicsUpdate(Enemy *enemy, const World *world, EnemyAction action, float deltaTime) {
    enemy->hitWall = false;

    // Save collision bounds from the previous frame.
    enemy->collision.previousBounds = enemy->collision.bounds;

    // Apply gravity.
    enemy->velocity.y += GRAVITY * deltaTime;

    if (action == ENEMY_ACTION_JUMP && enemy->onGround) {
        enemy->velocity.y = -enemy->config.jumpForce;
        enemy->onGround = false;
    }

    EnemyUpdateBounds(enemy);

    // Horizontal movement.
    enemy->position.x += enemy->velocity.x * deltaTime;

    EnemyUpdateBounds(enemy);

    // Horizontal collision resolution.
    Rectangle collisionSurface;

    if (WorldCheckCollision(world, &enemy->collision, &collisionSurface)) {
        if (enemy->onGround) {
            // Undo horizontal movement.
            enemy->position.x -= enemy->velocity.x * deltaTime;

            // Reverse direction.
            enemy->velocity.x = -enemy->velocity.x;
            enemy->facingRight = !enemy->facingRight;
            enemy->hitWall = true;

            EnemyUpdateBounds(enemy);
        }
    }

    enemy->collision.previousBounds = enemy->collision.bounds;

    // Vertical movement.
    enemy->position.y += enemy->velocity.y * deltaTime;

    EnemyUpdateBounds(enemy);

    if (WorldCheckCollision(world, &enemy->collision, &collisionSurface)) {
        float previousBottom = enemy->collision.previousBounds.y + enemy->collision.previousBounds.height;

        float previousTop = enemy->collision.previousBounds.y;

        float surfaceBottom = collisionSurface.y + collisionSurface.height;

        // Landing on a platform.
        if (enemy->velocity.y > 0.0f && previousBottom <= collisionSurface.y) {

            enemy->position.y =
                collisionSurface.y - enemy->collision.bounds.height - (enemy->collision.bounds.y - enemy->position.y);

            enemy->velocity.y = 0.0f;
            enemy->onGround = true;
        }
        // Hitting the underside of a platform.
        else if (enemy->velocity.y < 0.0f && previousTop >= surfaceBottom) {

            enemy->position.y = surfaceBottom - (enemy->collision.bounds.y - enemy->position.y);

            enemy->velocity.y = 0.0f;
        }

        EnemyUpdateBounds(enemy);
    } else {
        enemy->onGround = false;
    }
}

void EnemyUpdateBounds(Enemy *enemy) {
    if (enemy->facingRight) {
        enemy->collision.bounds = (Rectangle){enemy->position.x + enemy->config.collisionOffsetRightX,
                                              enemy->position.y + enemy->config.collisionOffsetRightY,
                                              enemy->config.collisionRightWidth, enemy->config.collisionRightHeight};
    } else {
        enemy->collision.bounds = (Rectangle){enemy->position.x + enemy->config.collisionOffsetLeftX,
                                              enemy->position.y + enemy->config.collisionOffsetLeftY,
                                              enemy->config.collisionLeftWidth, enemy->config.collisionLeftHeight};
    }
}
