#include "collision/collision.h"

bool CollisionCheck(const CollisionObject *a, const CollisionObject *b) {
    return CheckCollisionRecs(a->bounds, b->bounds);
}

bool CollisionCheckLanding(const CollisionObject *object, Rectangle surface) {
    float previousBottom = object->previousBounds.y + object->previousBounds.height;

    float currentBottom = object->bounds.y + object->bounds.height;

    bool movingDown = currentBottom > previousBottom;

    bool crossedSurface = previousBottom <= surface.y && currentBottom >= surface.y;

    bool horizontalOverlap =
        object->bounds.x < surface.x + surface.width && object->bounds.x + object->bounds.width > surface.x;

    return movingDown && crossedSurface && horizontalOverlap;
}
