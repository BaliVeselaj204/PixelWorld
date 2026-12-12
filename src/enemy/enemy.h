#ifndef ENEMY_H
#define ENEMY_H

#include "raylib.h"
#include <stdbool.h>

#define ENEMY_ANIMATION_FRAMES 4

typedef struct {
    Texture2D walkRight[ENEMY_ANIMATION_FRAMES];
    Texture2D walkLeft[ENEMY_ANIMATION_FRAMES];

    Vector2 position;
    Vector2 velocity;

    int currentFrame;
    float frameTimer;
    float frameSpeed;

    bool facingRight;
} Enemy;

void EnemyInit(Enemy *enemy, Vector2 position);
void EnemyUpdate(Enemy *enemy, float deltaTime);
void EnemyDraw(Enemy *enemy);
void EnemyUnload(Enemy *enemy);

#endif
