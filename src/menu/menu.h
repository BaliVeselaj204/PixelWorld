#ifndef MENU_H
#define MENU_H

#include "raylib.h"

typedef enum ButtonState { BUTTON_IDLE, BUTTON_HOVER, BUTTON_PRESSED } ButtonState;

typedef struct Menu {
    Texture2D background;
    Texture2D playButton;
    Texture2D playButtonPressed;
    Texture2D playButtonHover;
    Texture2D instructions;
    ButtonState playButtonState;
} Menu;

void MenuInit(Menu *menu);
bool MenuUpdate(Menu *menu);
void MenuDraw(Menu *menu);
void MenuUnload(Menu *menu);

#endif
