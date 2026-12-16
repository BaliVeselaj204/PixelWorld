#ifndef MENU_H
#define MENU_H

#include "button/button.h"
#include "raylib.h"

typedef enum {
    MENU_NONE,
    MENU_START,
    MENU_QUIT
} MenuAction;

typedef struct Menu {
    Texture2D background;
    Texture2D gameTitle;
    Button startButton;
    Button quitButton;
    Texture2D instructions;
    bool showInstructions;
} Menu;

void MenuInit(Menu *menu);
MenuAction MenuUpdate(Menu *menu);
void MenuDraw(Menu *menu);
void MenuUnload(Menu *menu);

#endif
