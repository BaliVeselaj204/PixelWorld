#ifndef ENEMY_H
#define ENEMY_H

#include "collision/collision.h"
#include "enemy/enemy_behavior_types.h"
#include "player/player.h"
#include "raylib.h"
#include <stdbool.h>

#define ENEMY_ANIMATION_FRAMES 4

#define ENEMY_COLLISION_OFFSET_X 40.0f
#define ENEMY_COLLISION_WIDTH 70.0f

typedef struct {
    Vector2 spawnPosition;

    EnemyBehaviorConfig behavior;

    char *walkRightTexturePath;
    char *walkLeftTexturePath;

    // Collision configuration
    float collisionOffsetRightX;
    float collisionOffsetRightY;
    float collisionRightWidth;
    float collisionRightHeight;

    float collisionOffsetLeftX;
    float collisionOffsetLeftY;
    float collisionLeftWidth;
    float collisionLeftHeight;

    float speed;
    float jumpForce;
} EnemyConfig;

typedef struct {
    EnemyConfig config;

    Texture2D walkRight[ENEMY_ANIMATION_FRAMES];
    Texture2D walkLeft[ENEMY_ANIMATION_FRAMES];

    Vector2 position;
    Vector2 velocity;

    CollisionObject collision;

    int currentFrame;
    float frameTimer;
    float frameSpeed;

    bool facingRight;
    bool onGround;
    bool isChasing;
    bool hitWall;
} Enemy;

void EnemyInit(Enemy *enemy, EnemyConfig config);
void EnemyUpdate(Enemy *enemy, const Player *player, const World *world, float deltaTime);
void EnemyDraw(Enemy *enemy);
void EnemyUnload(Enemy *enemy);
bool EnemyCheckCollision(const Enemy *enemy, const CollisionObject *object);

#endif
