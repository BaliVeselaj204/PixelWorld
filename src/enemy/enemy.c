#include "enemy/enemy.h"
#include "raylib.h"

void EnemyInit(Enemy *enemy, Vector2 position) {
    for (int i = 0; i < ENEMY_ANIMATION_FRAMES; i++) {
        enemy->walkRight[i] = LoadTexture(TextFormat("images/enemy/enemy_walk_right_%d.png", i + 1));
        enemy->walkLeft[i] = LoadTexture(TextFormat("images/enemy/enemy_walk_left_%d.png", i + 1));
    }

    enemy->position = position;
    enemy->velocity = (Vector2){0.0f, 0.0f};
    enemy->currentFrame = 0;
    enemy->frameTimer = 0;
    enemy->frameSpeed = 0.15f;
    enemy->facingRight = true;
}

void EnemyUpdate(Enemy *enemy, float deltaTime) {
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
}

void EnemyUnload(Enemy *enemy) {
    for (int i = 0; i < ENEMY_ANIMATION_FRAMES; i++) {
        UnloadTexture(enemy->walkRight[i]);
        UnloadTexture(enemy->walkLeft[i]);
    }
}
