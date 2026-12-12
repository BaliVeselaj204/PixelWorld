#include "door/door.h"
#include "raylib.h"

void DoorInit(Door *door, Vector2 position) {
    for (int i = 0; i < DOOR_ANIMATION_FRAMES; i++) {
        door->frames[i] = LoadTexture(TextFormat("images/door/door_%d.png", i + 1));
    }
    door->position = position;
    door->currentFrame = 0;
    door->frameTimer = 0;
    door->frameSpeed = 0.15f;
    door->animationDirection = DOOR_ANIMATION_FORWARD;
    door->state = DOOR_CLOSED;
    door->bounds = (Rectangle){position.x, position.y, (float)door->frames[0].width, (float)door->frames[0].height};
}

void DoorUpdate(Door *door, float deltaTime) {
    if (door->state != DOOR_OPENING && door->state != DOOR_CLOSING) {
        return;
    }

    door->frameTimer += deltaTime;

    while (door->frameTimer >= door->frameSpeed) {
        door->frameTimer -= door->frameSpeed;

        door->currentFrame += door->animationDirection;

        if (door->currentFrame >= DOOR_ANIMATION_FRAMES - 1) {
            door->currentFrame = DOOR_ANIMATION_FRAMES - 1;
            door->state = DOOR_OPEN;
            break;
        } else if (door->currentFrame <= 0) {
            door->currentFrame = 0;
            door->state = DOOR_CLOSED;
            break;
        }
    }
}

void DoorDraw(Door *door) {
    DrawTextureV(door->frames[door->currentFrame], door->position, WHITE);
}

void DoorOpen(Door *door) {
    if (door->state == DOOR_OPEN) {
        return;
    }

    door->state = DOOR_OPENING;
    door->animationDirection = DOOR_ANIMATION_FORWARD;
}
void DoorClose(Door *door) {
    if (door->state == DOOR_CLOSED) {
        return;
    }

    door->state = DOOR_CLOSING;
    door->animationDirection = DOOR_ANIMATION_BACKWARD;
}

void DoorUnload(Door *door) {
    for (int i = 0; i < DOOR_ANIMATION_FRAMES; i++) {
        UnloadTexture(door->frames[i]);
    }
}
