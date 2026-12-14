#ifndef UI_H
#define UI_H

#include "player/player.h"
#include "raylib.h"

typedef struct {
    Texture2D keyIcon;
} UI;

void UIInit(UI *ui);
void UIDraw(const UI *ui, const Player *player);
void UIUnload(UI *ui);

#endif
