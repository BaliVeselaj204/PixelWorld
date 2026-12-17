#include "enemy/enemy.h"
#include "collision/collision.h"
#include "enemy/enemy_animation.h"
#include "enemy/enemy_behavior.h"
#include "enemy/enemy_physics.h"
#include "player/player.h"
#include "raylib.h"
#include <stdlib.h>

void EnemyInit(Enemy *enemy, EnemyConfig config) {
    enemy->config = config;

    for (int i = 0; i < ENEMY_ANIMATION_FRAMES; i++) {
        enemy->walkRight[i] = LoadTexture(TextFormat(enemy->config.walkRightTexturePath, i + 1));
        enemy->walkLeft[i] = LoadTexture(TextFormat(enemy->config.walkLeftTexturePath, i + 1));
    }
    enemy->config.walkRightTexturePath = NULL;
    enemy->config.walkLeftTexturePath = NULL;

    enemy->position = config.spawnPosition;

    enemy->facingRight = true;

    EnemyUpdateBounds(enemy);
    enemy->collision.previousBounds = enemy->collision.bounds;

    enemy->isChasing = false;
    enemy->onGround = true;
    enemy->hitWall = false;
    enemy->velocity = (Vector2){enemy->config.speed, 0.0f};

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
