#ifndef ENEMY_BEHAVIOR_H
#define ENEMY_BEHAVIOR_H

#include "enemy/enemy.h"
#include "player/player.h"
#include "world/world.h"

typedef enum {
    ENEMY_ACTION_NONE,
    ENEMY_ACTION_JUMP
} EnemyAction;

EnemyAction EnemyBehaviorUpdate(Enemy *enemy, const Player *player, const World *world, float deltaTime);

#endif
