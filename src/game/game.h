#ifndef GAME_H
#define GAME_H

#include "death_screen/death_screen.h"
#include "level/level.h"
#include "menu/menu.h"
#include "pause_menu/pause_menu.h"
#include "player/player.h"
#include "ui/ui.h"

typedef enum GameState {
    GAME_MENU,
    GAME_PLAYING,
    GAME_PAUSED,
    GAME_DEAD
} GameState;

typedef struct {
    bool shouldClose;
    GameState currentState;
    float levelTransitionTimer;

    Menu menu;
    PauseMenu pauseMenu;
    DeathScreen deathScreen;
    UI ui;

    Player player;
    Level currentLevel;
    LevelID currentLevelID;
} Game;

void GameInit(Game *game);
void GameUpdate(Game *game, float deltaTime);
void GameLoadLevel(Game *game, LevelID levelID);
void GameDraw(Game *game);
void GameUnload(Game *game);

#endif
