#ifndef LEVEL_H
#define LEVEL_H

#include "door/door.h"
#include "raylib.h"
#include "world/world.h"

typedef enum {
    LEVEL_EVENT_NONE,
    LEVEL_EVENT_EXIT_REACHED
} LevelEvent;

typedef enum {
    LEVEL_1,
    LEVEL_2,
    LEVEL_3,
    LEVEL_COUNT
} LevelID;

typedef struct {
    const char *backgroundPath;
    Vector2 doorPosition;
    Vector2 playerSpawnPosition;
} LevelConfig;

typedef struct {
    World world;
    Door exitDoor;
    Vector2 playerSpawnPosition;
} Level;

void LevelInit(Level *level, LevelID levelID);
LevelEvent LevelUpdate(Level *level, Rectangle bounds, float deltaTime);
void LevelDraw(Level *level);
void LevelUnload(Level *level);

#endif
