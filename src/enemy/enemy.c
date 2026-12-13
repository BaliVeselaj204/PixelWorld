#include "enemy/enemy.h"
#include "raylib.h"

void EnemyInit(Enemy *enemy, EnemyConfig config) {
    for (int i = 0; i < ENEMY_ANIMATION_FRAMES; i++) {
        enemy->walkRight[i] = LoadTexture(TextFormat("images/enemy/enemy_walk_right_%d.png", i + 1));
        enemy->walkLeft[i] = LoadTexture(TextFormat("images/enemy/enemy_walk_left_%d.png", i + 1));
    }

    enemy->position = config.spawnPosition;
    enemy->bounds = (Rectangle){enemy->position.x, enemy->position.y, (float)enemy->walkRight[0].width,
                                (float)enemy->walkRight[0].height};

    enemy->velocity = (Vector2){100.0f, 0.0f};
    enemy->patrolLeft = config.patrolLeft;
    enemy->patrolRight = config.patrolRight;
    enemy->currentFrame = 0;
    enemy->frameTimer = 0.0f;
    enemy->frameSpeed = 0.15f;
    enemy->facingRight = true;
}

void EnemyUpdate(Enemy *enemy, float deltaTime) {
    if (enemy->position.x <= enemy->patrolLeft) {
        enemy->velocity.x = 100.0f;
        enemy->facingRight = true;
    }

    if (enemy->position.x >= enemy->patrolRight) {
        enemy->velocity.x = -100.0f;
        enemy->facingRight = false;
    }

    enemy->position.x += enemy->velocity.x * deltaTime;
    enemy->position.y += enemy->velocity.y * deltaTime;
    enemy->frameTimer += deltaTime;

    if (enemy->frameTimer >= enemy->frameSpeed) {
        enemy->frameTimer -= enemy->frameSpeed;
        enemy->currentFrame = (enemy->currentFrame + 1) % ENEMY_ANIMATION_FRAMES;
    }

    // Keep bounds synchronized
    enemy->bounds.x = enemy->position.x;
    enemy->bounds.y = enemy->position.y;
}

void EnemyDraw(Enemy *enemy) {
    if (enemy->facingRight) {
        DrawTextureV(enemy->walkRight[enemy->currentFrame], enemy->position, WHITE);
    } else {
        DrawTextureV(enemy->walkLeft[enemy->currentFrame], enemy->position, WHITE);
    }
}

void EnemyUnload(Enemy *enemy) {
    for (int i = 0; i < ENEMY_ANIMATION_FRAMES; i++) {
        UnloadTexture(enemy->walkRight[i]);
        UnloadTexture(enemy->walkLeft[i]);
    }
}
