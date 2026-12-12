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

void DoorOpen(Door *door) {
    if (door->state != DOOR_OPEN) {
        door->state = DOOR_OPENING;
        door->animationDirection = DOOR_ANIMATION_FORWARD;
    };
}
void DoorClose(Door *door) {
    if (door->state != DOOR_CLOSED) {
        door->state = DOOR_CLOSING;
        door->animationDirection = DOOR_ANIMATION_BACKWARD;
    }
}
