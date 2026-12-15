#ifndef LEVEL_LOADER_H
#define LEVEL_LOADER_H

#include "level/level.h"
#include <stdbool.h>

bool LevelConfigLoad(LevelConfig *config, const char *filePath);
void LevelConfigUnload(LevelConfig *config);

#endif
