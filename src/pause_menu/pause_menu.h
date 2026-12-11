#ifndef PAUSE_MENU_H
#define PAUSE_MENU_H

#include "raylib.h"

typedef struct Menu {
    Texture2D background;
    Texture2D instructions;
} Menu;

void MenuInit(Menu *menu);
bool MenuUpdate(Menu *menu);
void MenuDraw(Menu *menu);
void MenuUnload(Menu *menu);

#endif
