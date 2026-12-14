#ifndef ENEMY_PHYSICS_H
#define ENEMY_PHYSICS_H

#include "enemy/enemy.h"
#include "enemy/enemy_behavior.h"
#include "world/world.h"

void EnemyPhysicsUpdate(Enemy *enemy, const World *world, EnemyAction action, float deltaTime);
void EnemyUpdateBounds(Enemy *enemy);

#endif
