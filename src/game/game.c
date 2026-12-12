#include "game/game.h"
#include "level/level.h"
#include "menu/menu.h"
#include "pause_menu/pause_menu.h"
#include "player/player.h"
#include "raylib.h"
#include "world/world.h"

static void GameUpdateCursor(Game *game);

void GameInit(Game *game) {
    game->shouldClose = false;
    game->currentState = GAME_MENU;

    MenuInit(&game->menu);
    PauseMenuInit(&game->pauseMenu);
    PlayerInit(&game->player);
    LevelInit(&game->currentLevel);
}

void GameUpdate(Game *game, float deltaTime) {
    switch (game->currentState) {
    case GAME_MENU:
        if (MenuUpdate(&game->menu)) {
            game->currentState = GAME_PLAYING;
        }
        break;

    case GAME_PLAYING:
        if (IsKeyPressed(KEY_SPACE)) {
            game->currentState = GAME_PAUSED;
        } else {
            PlayerUpdate(&game->player, deltaTime);
        }
        break;

    case GAME_PAUSED:
        PauseMenuAction action = PauseMenuUpdate(&game->pauseMenu);

        if (action == PAUSE_MENU_RESUME) {
            game->currentState = GAME_PLAYING;
        } else if (action == PAUSE_MENU_QUIT) {
            game->shouldClose = true;
        }
        break;
    }

    GameUpdateCursor(game);
}

void GameDraw(Game *game) {
    switch (game->currentState) {
    case GAME_MENU:
        MenuDraw(&game->menu);
        break;

    case GAME_PLAYING:
        LevelDraw(&game->currentLevel);
        PlayerDraw(&game->player);
        break;

    case GAME_PAUSED:
        PauseMenuDraw(&game->pauseMenu);
        break;
    }
}

void GameUnload(Game *game) {
    MenuUnload(&game->menu);
    PauseMenuUnload(&game->pauseMenu);
    PlayerUnload(&game->player);
    LevelUnload(&game->currentLevel);
}

static void GameUpdateCursor(Game *game) {
    if (game->currentState == GAME_PLAYING) {
        HideCursor();
    } else {
        ShowCursor();
    }
}
