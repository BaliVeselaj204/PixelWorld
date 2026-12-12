#ifndef MENU_H
#define MENU_H

#include "button/button.h"
#include "raylib.h"

typedef struct Menu {
    Texture2D background;
    Texture2D gameTitle;
    Button startButton;
    Texture2D instructions;
} Menu;

void MenuInit(Menu *menu);
bool MenuUpdate(Menu *menu);
void MenuDraw(Menu *menu);
void MenuUnload(Menu *menu);

#endif
