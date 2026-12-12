#ifndef LEVEL_H
#define LEVEL_H

#include "world/world.h"

typedef struct {
    World world;
} Level;

void LevelInit(Level *level);
void LevelUpdate(Level *level, float deltaTime);
void LevelDraw(Level *level);
void LevelUnload(Level *level);

#endif
