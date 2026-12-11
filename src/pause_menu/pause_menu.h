#ifndef PAUSE_MENU_H
#define PAUSE_MENU_H

#include "button/button.h"
#include "raylib.h"

typedef enum { PAUSE_MENU_NONE, PAUSE_MENU_RESUME, PAUSE_MENU_QUIT } PauseMenuAction;

typedef struct {
    Texture2D background;
    Button resumeButton;
    Button quitButton;
} PauseMenu;

void PauseMenuInit(PauseMenu *menu);
PauseMenuAction PauseMenuUpdate(PauseMenu *menu);
void PauseMenuDraw(PauseMenu *menu);
void PauseMenuUnload(PauseMenu *menu);

#endif
