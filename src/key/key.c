#include "key/key.h"
#include "raylib.h"

void KeyInit(Key *key, Vector2 position) {

    for (int i = 0; i < KEY_ANIMATION_FRAMES; i++) {
        key->frames[i] = LoadTexture(TextFormat("images/key/key_spin_%d.png", i + 1));
    }
    key->position = position;
    key->currentFrame = 0;
    key->frameTimer = 0;
    key->frameSpeed = 0.15f;
    key->collision.bounds =
        (Rectangle){position.x, position.y, (float)key->frames[0].width, (float)key->frames[0].height};
    key->collision.previousBounds = key->collision.bounds;
    key->collected = false;
}

void KeyUpdate(Key *key, float deltaTime) {
    if (key->collected) {
        return;
    }

    key->frameTimer += deltaTime;

    while (key->frameTimer >= key->frameSpeed) {
        key->frameTimer -= key->frameSpeed;
        key->currentFrame = (key->currentFrame + 1) % KEY_ANIMATION_FRAMES;
    }
}

void KeyDraw(const Key *key) {
    if (key->collected) {
        return;
    }

    DrawTextureV(key->frames[key->currentFrame], key->position, WHITE);
}

void KeyUnload(Key *key) {
    for (int i = 0; i < KEY_ANIMATION_FRAMES; i++) {
        UnloadTexture(key->frames[i]);
    }
}
