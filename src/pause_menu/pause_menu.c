#include "pause_menu/pause_menu.h"
#include "button/button.h"
#include "config/layout.h"
#include "raylib.h"

void PauseMenuInit(PauseMenu *menu) {
    menu->background = LoadTexture("images/menu/menu_background.png");
    ButtonInit(&menu->resumeButton, "images/pause_menu/resume_button.png",
               "images/pause_menu/resume_button_pressed.png", "images/pause_menu/resume_button_hover.png",
               (Vector2){0, 0});
    ButtonInit(&menu->quitButton, "images/pause_menu/quit_button.png", "images/pause_menu/quit_button_pressed.png",
               "images/pause_menu/quit_button_hover.png", (Vector2){0, 0});

    float centerX = GetScreenWidth() * MENU_FOCAL_X_RATIO;
    float centerY = GetScreenHeight() * MENU_FOCAL_Y_RATIO;
    float gap = 20.0f;

    // Resume button centered on the focal point
    menu->resumeButton.bounds.x = centerX - menu->resumeButton.bounds.width / 2.0f;
    menu->resumeButton.bounds.y = centerY - menu->resumeButton.bounds.height / 2.0f;

    // Quit button directly below, centered on the same x
    menu->quitButton.bounds.x = centerX - menu->quitButton.bounds.width / 2.0f;
    menu->quitButton.bounds.y = menu->resumeButton.bounds.y + menu->resumeButton.bounds.height + gap;
}

PauseMenuAction PauseMenuUpdate(PauseMenu *menu) {
    if (ButtonUpdate(&menu->resumeButton)) {
        return PAUSE_MENU_RESUME;
    }

    if (ButtonUpdate(&menu->quitButton)) {
        return PAUSE_MENU_QUIT;
    }

    return PAUSE_MENU_NONE;
}

void PauseMenuDraw(PauseMenu *menu) {
    DrawTexture(menu->background, 0, 0, WHITE);
    ButtonDraw(&menu->resumeButton);
    ButtonDraw(&menu->quitButton);
}

void PauseMenuUnload(PauseMenu *menu) {
    UnloadTexture(menu->background);
    ButtonUnload(&menu->resumeButton);
    ButtonUnload(&menu->quitButton);
}
