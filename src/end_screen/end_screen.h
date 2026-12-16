#ifndef END_SCREEN_H
#define END_SCREEN_H

#include "button/button.h"
#include "raylib.h"

typedef enum {
    END_SCREEN_NONE,
    END_SCREEN_MENU
} EndScreenAction;

typedef struct {
    Texture2D background;
    Font font;
    Button menuButton;
} EndScreen;

void EndScreenInit(EndScreen *screen);
EndScreenAction EndScreenUpdate(EndScreen *screen);
void EndScreenDraw(EndScreen *screen);
void EndScreenUnload(EndScreen *screen);

#endif
