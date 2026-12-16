#include "game/game.h"
#include "death_screen/death_screen.h"
#include "end_screen/end_screen.h"
#include "level/level.h"
#include "menu/menu.h"
#include "pause_menu/pause_menu.h"
#include "player/player.h"
#include "raylib.h"
#include "ui/ui.h"
#include <stdlib.h>
#include <string.h>

static void GameUpdateCursor(Game *game);

static int CompareLevelPaths(const void *a, const void *b) {
    const char *pathA = *(const char **)a;
    const char *pathB = *(const char **)b;

    return strcmp(pathA, pathB);
}

void GameInit(Game *game) {
    game->shouldClose = false;
    game->currentState = GAME_MENU;
    game->levelTransitionTimer = 0.0f;

    MenuInit(&game->menu);
    PauseMenuInit(&game->pauseMenu);
    DeathScreenInit(&game->deathScreen);
    EndScreenInit(&game->endScreen);
    UIInit(&game->ui);

    PlayerInit(&game->player);

    game->levelFiles = LoadDirectoryFilesEx("levels", ".json", false);

    if (game->levelFiles.count == 0) {
        TraceLog(LOG_ERROR, "No level files found!");
        game->shouldClose = true;
        return;
    }

    qsort(game->levelFiles.paths, game->levelFiles.count, sizeof(char *), CompareLevelPaths);

    game->currentLevelIndex = STARTING_LEVEL_INDEX;
    game->currentLevel = (Level){0};

    if (!GameLoadLevel(game, game->levelFiles.paths[game->currentLevelIndex])) {
        game->shouldClose = true;
        return;
    }
}

bool GameLoadLevel(Game *game, const char *filePath) {
    LevelUnload(&game->currentLevel);
    game->currentLevel = (Level){0};

    if (!LevelInit(&game->currentLevel, filePath)) {
        TraceLog(LOG_ERROR, "Could not initialize level: %s", filePath);
        return false;
    }

    game->player.state = PLAYER_ALIVE;
    game->player.moving = false;
    game->player.onGround = true;
    game->player.direction = PLAYER_FACING_RIGHT;
    game->player.hasKey = false;

    game->player.position = game->currentLevel.playerSpawnPosition;
    game->player.velocity = (Vector2){0.0f, 0.0f};

    game->player.currentFrame = 0;
    game->player.frameTimer = 0.0f;

    game->player.collision.bounds.x = game->player.position.x;
    game->player.collision.bounds.y = game->player.position.y;
    game->player.collision.previousBounds = game->player.collision.bounds;

    game->levelTransitionTimer = 0.0f;

    return true;
}

void GameUpdate(Game *game, float deltaTime) {
    switch (game->currentState) {
    case GAME_MENU: {
        MenuAction action = MenuUpdate(&game->menu);

        if (action == MENU_START) {
            game->currentLevelIndex = STARTING_LEVEL_INDEX;

            if (!GameLoadLevel(game, game->levelFiles.paths[game->currentLevelIndex])) {
                game->shouldClose = true;
                break;
            }
            game->currentState = GAME_PLAYING;
        } else if (action == MENU_QUIT) {
            game->shouldClose = true;
        }
        break;
    }

    case GAME_PLAYING:
        if (IsKeyPressed(KEY_SPACE)) {
            game->currentState = GAME_PAUSED;
        } else {
            PlayerUpdate(&game->player, &game->currentLevel.world, deltaTime);

            if (game->player.state == PLAYER_DEAD) {
                game->currentState = GAME_DEAD;
                break;
            }

            LevelEvent event = LevelUpdate(&game->currentLevel, &game->player, deltaTime);
            if (event == LEVEL_EVENT_PLAYER_HIT) {
                PlayerDie(&game->player);
            } else if (event == LEVEL_EVENT_EXIT_REACHED) {
                game->levelTransitionTimer += deltaTime;

                if (game->levelTransitionTimer >= 0.3f) {
                    if (game->currentLevelIndex + 1 < game->levelFiles.count) {
                        game->currentLevelIndex++;

                        if (!GameLoadLevel(game, game->levelFiles.paths[game->currentLevelIndex])) {
                            game->shouldClose = true;
                        }
                    } else {
                        game->currentState = GAME_COMPLETED;
                    }

                    game->levelTransitionTimer = 0.0f;
                }
            } else {
                game->levelTransitionTimer = 0.0f;
            }
        }
        break;

    case GAME_PAUSED: {
        PauseMenuAction action = PauseMenuUpdate(&game->pauseMenu);

        if (action == PAUSE_MENU_RESUME) {
            game->currentState = GAME_PLAYING;
        } else if (action == PAUSE_MENU_QUIT) {
            game->shouldClose = true;
        }
        break;
    }

    case GAME_DEAD: {
        DeathScreenAction deathScreenAction = DeathScreenUpdate(&game->deathScreen);
        if (deathScreenAction == DEATH_SCREEN_RETRY) {
            if (GameLoadLevel(game, game->levelFiles.paths[game->currentLevelIndex])) {
                game->currentState = GAME_PLAYING;
            } else {
                game->shouldClose = true;
            }
        } else if (deathScreenAction == DEATH_SCREEN_QUIT) {
            game->shouldClose = true;
        }
        break;
    }

    case GAME_COMPLETED: {
        EndScreenAction action = EndScreenUpdate(&game->endScreen);

        if (action == END_SCREEN_MENU) {
            game->menu.showInstructions = false;
            game->currentState = GAME_MENU;
        }

        break;
    }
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
        UIDraw(&game->ui, &game->player);
        break;

    case GAME_PAUSED:
        PauseMenuDraw(&game->pauseMenu);
        break;

    case GAME_DEAD:
        DeathScreenDraw(&game->deathScreen);
        break;

    case GAME_COMPLETED:
        EndScreenDraw(&game->endScreen);
        break;
    }
}

void GameUnload(Game *game) {
    MenuUnload(&game->menu);
    PauseMenuUnload(&game->pauseMenu);
    DeathScreenUnload(&game->deathScreen);
    EndScreenUnload(&game->endScreen);
    UIUnload(&game->ui);

    PlayerUnload(&game->player);
    LevelUnload(&game->currentLevel);
    UnloadDirectoryFiles(game->levelFiles);
}

static void GameUpdateCursor(Game *game) {
    if (game->currentState == GAME_PLAYING) {
        HideCursor();
    } else {
        ShowCursor();
    }
}
