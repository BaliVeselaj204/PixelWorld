#include "enemy/enemy.h"
#include "collision/collision.h"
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

    enemy->velocity = (Vector2){100.0f, 0.0f};
    enemy->patrolLeft = config.patrolLeft;
    enemy->patrolRight = config.patrolRight;
    enemy->currentFrame = 0;
    enemy->frameTimer = 0.0f;
    enemy->frameSpeed = 0.15f;
    enemy->facingRight = true;
}

void EnemyUpdate(Enemy *enemy, float deltaTime) {
    enemy->collision.previousBounds = enemy->collision.bounds;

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

    enemy->collision.bounds.x = enemy->position.x + ENEMY_COLLISION_OFFSET_X;
    enemy->collision.bounds.y = enemy->position.y;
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
