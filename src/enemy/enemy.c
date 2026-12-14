#include "enemy/enemy.h"
#include "collision/collision.h"
#include "enemy/enemy_animation.h"
#include "enemy/enemy_behavior.h"
#include "enemy/enemy_physics.h"
#include "player/player.h"
#include "raylib.h"

void EnemyInit(Enemy *enemy, EnemyConfig config) {
    for (int i = 0; i < ENEMY_ANIMATION_FRAMES; i++) {
        enemy->walkRight[i] = LoadTexture(TextFormat(config.walkRightTexturePath, i + 1));
        enemy->walkLeft[i] = LoadTexture(TextFormat(config.walkLeftTexturePath, i + 1));
    }

    enemy->position = config.spawnPosition;

    enemy->collisionOffsetRightX = config.collisionOffsetRightX;
    enemy->collisionOffsetRightY = config.collisionOffsetRightY;
    enemy->collisionRightWidth = config.collisionRightWidth;
    enemy->collisionRightHeight = config.collisionRightHeight;

    enemy->collisionOffsetLeftX = config.collisionOffsetLeftX;
    enemy->collisionOffsetLeftY = config.collisionOffsetLeftY;
    enemy->collisionLeftWidth = config.collisionLeftWidth;
    enemy->collisionLeftHeight = config.collisionLeftHeight;

    enemy->facingRight = true;

    EnemyUpdateBounds(enemy);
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
}

void EnemyUpdate(Enemy *enemy, const Player *player, const World *world, float deltaTime) {
    EnemyAction action = EnemyBehaviorUpdate(enemy, player, world, deltaTime);

    EnemyPhysicsUpdate(enemy, world, action, deltaTime);

    EnemyAnimationUpdate(enemy, deltaTime);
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
