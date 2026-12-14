#ifndef PIXELWORLD_KEY_H
#define PIXELWORLD_KEY_H

#include "collision/collision.h"

#define KEY_ANIMATION_FRAMES 8

typedef struct {
    Texture2D frames[KEY_ANIMATION_FRAMES];

    Vector2 position;
    CollisionObject collision;

    int currentFrame;
    float frameTimer;
    float frameSpeed;

    bool collected;
} Key;

void KeyInit(Key *key, Vector2 position);
void KeyUpdate(Key *key, float deltaTime);
void KeyDraw(const Key *key);
void KeyUnload(Key *key);

#endif
