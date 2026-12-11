#include "button/button.h"
#include "raylib.h"

void ButtonInit(Button *button, const char *idleButton, const char *pressedButton, const char *hoverButton,
                Vector2 pos) {
    button->idleButton = LoadTexture(idleButton);
    button->pressedButton = LoadTexture(pressedButton);
    button->hoverButton = LoadTexture(hoverButton);
    button->bounds = (Rectangle){pos.x, pos.y, (float)button->idleButton.width, (float)button->idleButton.height};
    button->buttonState = BUTTON_IDLE;
}

bool ButtonUpdate(Button *button) {
    Vector2 mousePosition = GetMousePosition();
    bool isHovering = CheckCollisionPointRec(mousePosition, button->bounds);
    bool isPressed = IsMouseButtonDown(MOUSE_BUTTON_LEFT) && isHovering;
    bool isClicked = IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && isHovering;

    if (isPressed) {
        button->buttonState = BUTTON_PRESSED;
    } else if (isHovering) {
        button->buttonState = BUTTON_HOVER;
    } else {
        button->buttonState = BUTTON_IDLE;
    }

    return isClicked;
}

void ButtonDraw(Button *button) {
    switch (button->buttonState) {
    case BUTTON_IDLE:
        DrawTexture(button->idleButton, button->bounds.x, button->bounds.y, WHITE);
        break;

    case BUTTON_HOVER:
        DrawTexture(button->hoverButton, button->bounds.x, button->bounds.y, WHITE);
        break;

    case BUTTON_PRESSED:
        DrawTexture(button->pressedButton, button->bounds.x, button->bounds.y, WHITE);
        break;
    }
}

void ButtonUnload(Button *button) {
    UnloadTexture(button->idleButton);
    UnloadTexture(button->pressedButton);
    UnloadTexture(button->hoverButton);
}
