#ifndef COLLISION_H
#define COLLISION_H

#include "raylib.h"

typedef struct {
    Rectangle bounds;
    Rectangle previousBounds;
} CollisionObject;

bool CollisionCheck(const CollisionObject *a, const CollisionObject *b);

bool CollisionCheckLanding(const CollisionObject *object, Rectangle surface);

#endif
