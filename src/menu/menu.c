#include "menu.h"
#include "button/button.h"
#include "config/layout.h"
#include "raylib.h"

void MenuInit(Menu *menu) {
    menu->background = LoadTexture("images/ui/menu_background.png");
    menu->gameTitle = LoadTexture("images/ui/pixelworld_title.png");
    menu->instructions = LoadTexture("images/ui/arrow_keys_hint.png");
    ButtonInit(&menu->startButton, "images/buttons/play_button.png", "images/buttons/play_button_pressed.png",
               "images/buttons/play_button_hover.png", (Vector2){0, 0});
    ButtonInit(&menu->quitButton, "images/buttons/quit_button.png", "images/buttons/quit_button_pressed.png",
               "images/buttons/quit_button_hover.png", (Vector2){0, 0});

    menu->startButton.bounds.x = GetScreenWidth() * MENU_FOCAL_X_RATIO - menu->startButton.bounds.width / 2.0f;
    menu->startButton.bounds.y = GetScreenHeight() * MENU_FOCAL_Y_RATIO - menu->startButton.bounds.height / 2.0f;

    float buttonGap = 20.0f;

    menu->quitButton.bounds.x = GetScreenWidth() * MENU_FOCAL_X_RATIO - menu->quitButton.bounds.width / 2.0f;
    menu->quitButton.bounds.y = menu->startButton.bounds.y + menu->startButton.bounds.height + buttonGap;

    menu->showInstructions = true;
}

MenuAction MenuUpdate(Menu *menu) {
    if (ButtonUpdate(&menu->startButton)) {
        return MENU_START;
    }

    if (!menu->showInstructions) {
        if (ButtonUpdate(&menu->quitButton)) {
            return MENU_QUIT;
        }
    }

    return MENU_NONE;
}

void MenuDraw(Menu *menu) {
    float instructionsX = (GetScreenWidth() - menu->instructions.width) / 2.0f;
    float buttonGap = 20.0f;
    float instructionsY = menu->startButton.bounds.y + menu->startButton.bounds.height + buttonGap;

    float gameTitleX = (GetScreenWidth() - menu->gameTitle.width) / 2.0f;
    float titleGap = 30.0f;
    float gameTitleY = menu->startButton.bounds.y - menu->gameTitle.height - titleGap;

    DrawTexture(menu->background, 0, 0, WHITE);
    DrawTexture(menu->gameTitle, gameTitleX, gameTitleY, WHITE);
    ButtonDraw(&menu->startButton);

    if (menu->showInstructions) {
        DrawTexture(menu->instructions, instructionsX, instructionsY, WHITE);
    } else {
        ButtonDraw(&menu->quitButton);
    }
}

void MenuUnload(Menu *menu) {
    UnloadTexture(menu->background);
    UnloadTexture(menu->gameTitle);
    UnloadTexture(menu->instructions);
    ButtonUnload(&menu->startButton);
    ButtonUnload(&menu->quitButton);
}
