#ifndef ENEMY_BEHAVIOR_H
#define ENEMY_BEHAVIOR_H

#include "enemy/enemy.h"
#include "player/player.h"
#include "world/world.h"

// ---- Chase behaviour -------------------------------------------------------
#define ENEMY_STOP_THRESHOLD 16.0f
#define ENEMY_VERTICAL_SEARCH_RANGE 100.0f
#define ENEMY_CLIMB_THRESHOLD 80.0f

// ---- Jump detection ---------------------------------------------------------
#define JUMP_MIN_STEP_HEIGHT 2.0f
#define JUMP_APEX_MARGIN 4.0f
#define JUMP_LANDING_MARGIN 32.0f

EnemyAction EnemyBehaviorUpdate(Enemy *enemy, const Player *player, const World *world, float deltaTime);

#endif
