#ifndef ENEMY_BEHAVIOR_TYPES_H
#define ENEMY_BEHAVIOR_TYPES_H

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
    float loseTargetRange;
    float patrolLeft;
    float patrolRight;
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

#endif
