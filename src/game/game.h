#ifndef GAME_H
#define GAME_H

#include "level/level.h"
#include "menu/menu.h"
#include "pause_menu/pause_menu.h"
#include "player/player.h"

typedef enum GameState { GAME_MENU, GAME_PLAYING, GAME_PAUSED } GameState;

typedef struct {
    bool shouldClose;
    GameState currentState;

    Menu menu;
    PauseMenu pauseMenu;
    Player player;
    Level currentLevel;
} Game;

void GameInit(Game *game);
void GameUpdate(Game *game, float deltaTime);
void GameDraw(Game *game);
void GameUnload(Game *game);

#endif
