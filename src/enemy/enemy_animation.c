#include "enemy_animation.h"

void EnemyAnimationUpdate(Enemy *enemy, float deltaTime) {
    enemy->frameTimer += deltaTime;

    if (enemy->frameTimer >= enemy->frameSpeed) {
        enemy->frameTimer -= enemy->frameSpeed;
        enemy->currentFrame = (enemy->currentFrame + 1) % ENEMY_ANIMATION_FRAMES;
    }
}
