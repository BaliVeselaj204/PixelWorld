#include "level/level.h"

void LevelInit(Level *level) {
    WorldInit(&level->world);
}

void LevelUpdate(Level *level, float deltaTime) {
    (void)level;
    (void)deltaTime;
}

void LevelDraw(Level *level) {
    WorldDraw(&level->world);
}

void LevelUnload(Level *level) {
    WorldUnload(&level->world);
}
