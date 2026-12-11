#include "menu.h"
#include "raylib.h"

void MenuInit(Menu *menu) {
    ShowCursor();
    menu->background = LoadTexture("images/menu/menu_background.png");
    menu->playButton = LoadTexture("images/menu/play_button.png");
    menu->playButtonPressed = LoadTexture("images/menu/play_button_pressed.png");
    menu->playButtonHover = LoadTexture("images/menu/play_button_hover.png");
    menu->instructions = LoadTexture("images/menu/arrow_keys_hint.png");
}

bool MenuUpdate(Menu *menu) {
    Vector2 mousePosition = GetMousePosition();
    float buttonX = (GetScreenWidth() - menu->playButton.width) / 2.0f;
    float buttonY = (GetScreenHeight() - menu->playButton.height) / 2.0f;
    Rectangle buttonBounds = {buttonX, buttonY, (float)menu->playButton.width, (float)menu->playButton.height};
    bool isHovering = CheckCollisionPointRec(mousePosition, buttonBounds);
    bool isPressed = IsMouseButtonDown(MOUSE_BUTTON_LEFT) && isHovering;
    bool isClicked = IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && isHovering;

    if (isPressed) {
        menu->playButtonState = BUTTON_PRESSED;
    } else if (isHovering) {
        menu->playButtonState = BUTTON_HOVER;
    } else {
        menu->playButtonState = BUTTON_IDLE;
    }

    return isClicked;
}

void MenuDraw(Menu *menu) {
    float buttonX = (GetScreenWidth() - menu->playButton.width) / 2.0f;
    float buttonY = (GetScreenHeight() - menu->playButton.height) / 2.0f;
    float instructionsX = (GetScreenWidth() - menu->instructions.width) / 2.0f;
    float instructionsY = buttonY + menu->playButton.height + 20;

    DrawTexture(menu->background, 0, 0, WHITE);
    DrawTexture(menu->instructions, instructionsX, instructionsY, WHITE);

    switch (menu->playButtonState) {
    case BUTTON_IDLE:
        DrawTexture(menu->playButton, buttonX, buttonY, WHITE);
        break;

    case BUTTON_HOVER:
        DrawTexture(menu->playButtonHover, buttonX, buttonY, WHITE);
        break;

    case BUTTON_PRESSED:
        DrawTexture(menu->playButtonPressed, buttonX, buttonY, WHITE);
        break;
    }
}

void MenuUnload(Menu *menu) {
    UnloadTexture(menu->background);
    UnloadTexture(menu->playButton);
    UnloadTexture(menu->playButtonPressed);
    UnloadTexture(menu->playButtonHover);
    UnloadTexture(menu->instructions);
}
