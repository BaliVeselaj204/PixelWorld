#ifndef ENEMY_H
#define ENEMY_H

#include "collision/collision.h"
#include "player/player.h"
#include "raylib.h"
#include "world/world.h"
#include <stdbool.h>

#define ENEMY_ANIMATION_FRAMES 4

#define ENEMY_COLLISION_OFFSET_X 40.0f
#define ENEMY_COLLISION_WIDTH 70.0f

typedef enum {
    ENEMY_BEHAVIOR_PATROL,
    ENEMY_BEHAVIOR_CHASE,
    ENEMY_BEHAVIOR_RANGED
} EnemyBehavior;

typedef struct {
    Vector2 spawnPosition;

    EnemyBehavior behavior;

    float patrolLeft;
    float patrolRight;

    float collisionOffsetRightX;
    float collisionOffsetRightY;
    float collisionRightWidth;
    float collisionRightHeight;

    float collisionOffsetLeftX;
    float collisionOffsetLeftY;
    float collisionLeftWidth;
    float collisionLeftHeight;

    const char *walkRightTexturePath;
    const char *walkLeftTexturePath;
} EnemyConfig;

typedef struct {
    Texture2D walkRight[ENEMY_ANIMATION_FRAMES];
    Texture2D walkLeft[ENEMY_ANIMATION_FRAMES];

    EnemyBehavior behavior;

    Vector2 position;
    Vector2 velocity;
    CollisionObject collision;

    float patrolLeft;
    float patrolRight;

    float jumpForce;
    float speed;

    int currentFrame;
    float frameTimer;
    float frameSpeed;

    float collisionOffsetRightX;
    float collisionOffsetRightY;
    float collisionRightWidth;
    float collisionRightHeight;

    float collisionOffsetLeftX;
    float collisionOffsetLeftY;
    float collisionLeftWidth;
    float collisionLeftHeight;

    bool facingRight;
    bool onGround;
} Enemy;

void EnemyInit(Enemy *enemy, EnemyConfig config);
void EnemyUpdate(Enemy *enemy, const Player *player, const World *world, float deltaTime);
void EnemyDraw(Enemy *enemy);
void EnemyUnload(Enemy *enemy);
bool EnemyCheckCollision(const Enemy *enemy, const CollisionObject *object);

#endif
