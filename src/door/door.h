#ifndef DOOR_H
#define DOOR_H

#include "raylib.h"

#define DOOR_ANIMATION_FRAMES 4

#define DOOR_ANIMATION_FORWARD 1
#define DOOR_ANIMATION_BACKWARD -1

#define DOOR_ALIGNMENT_THRESHOLD 20.0f
#define DOOR_VERTICAL_THRESHOLD 30.0f

typedef enum {
    DOOR_CLOSED,
    DOOR_OPENING,
    DOOR_OPEN,
    DOOR_CLOSING
} DoorState;

typedef struct {
    Texture2D frames[DOOR_ANIMATION_FRAMES];
    Vector2 position;
    Rectangle bounds;
    int currentFrame;
    float frameTimer;
    float frameSpeed;
    int animationDirection;
    DoorState state;
} Door;

void DoorInit(Door *door, Vector2 position);
void DoorOpen(Door *door);
void DoorClose(Door *door);
void DoorUpdate(Door *door, float deltaTime);
void DoorDraw(Door *door);
void DoorUnload(Door *door);

#endif
