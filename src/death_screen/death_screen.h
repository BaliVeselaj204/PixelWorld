#ifndef DEATH_SCREEN_H
#define DEATH_SCREEN_H

#include "button/button.h"
#include "raylib.h"

typedef enum {
    DEATH_SCREEN_NONE,
    DEATH_SCREEN_RETRY,
    DEATH_SCREEN_QUIT
} DeathScreenAction;

typedef struct {
    Texture2D background;
    Texture2D youDiedText;
    Button retryButton;
    Button quitButton;
} DeathScreen;

void DeathScreenInit(DeathScreen *screen);
DeathScreenAction DeathScreenUpdate(DeathScreen *screen);
void DeathScreenDraw(DeathScreen *screen);
void DeathScreenUnload(DeathScreen *screen);

#endif
