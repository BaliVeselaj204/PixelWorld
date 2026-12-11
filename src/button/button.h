#ifndef BUTTON_H
#define BUTTON_H

#include "raylib.h"

typedef enum ButtonState { BUTTON_IDLE, BUTTON_HOVER, BUTTON_PRESSED } ButtonState;

typedef struct {
    Texture2D idleButton;
    Texture2D pressedButton;
    Texture2D hoverButton;
    ButtonState buttonState;
    Rectangle bounds;
} Button;

void ButtonInit(Button *button, const char *idleButton, const char *pressedButton, const char *hoverButton,
                Vector2 pos);
bool ButtonUpdate(Button *button);
void ButtonDraw(Button *button);
void ButtonUnload(Button *button);

#endif
