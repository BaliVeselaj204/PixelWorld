#ifndef ENEMY_BEHAVIOR_H
#define ENEMY_BEHAVIOR_H

#include "enemy/enemy.h"
#include "player/player.h"
#include "world/world.h"

typedef enum {
    ENEMY_BEHAVIOR_PATROL,
    ENEMY_BEHAVIOR_CHASE,
    ENEMY_BEHAVIOR_RANGED
} EnemyBehavior;

typedef struct {
    float left;
    float right;
} EnemyPatrolConfig;

typedef struct {
    float detectionRange;
} EnemyChaseConfig;

typedef struct {
    float attackRange;
    float attackCooldown;
} EnemyRangedConfig;

typedef struct {
    EnemyBehavior type;

    union {
        EnemyPatrolConfig patrol;
        EnemyChaseConfig chase;
        EnemyRangedConfig ranged;
    } config;

} EnemyBehaviorConfig;

typedef enum {
    ENEMY_ACTION_NONE,
    ENEMY_ACTION_JUMP
} EnemyAction;

EnemyAction EnemyBehaviorUpdate(Enemy *enemy, const Player *player, const World *world, float deltaTime);

#endif
