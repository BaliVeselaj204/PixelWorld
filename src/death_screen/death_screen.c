#include "death_screen/death_screen.h"
#include "button/button.h"
#include "config/layout.h"
#include "raylib.h"

void DeathScreenInit(DeathScreen *screen) {
    screen->background = LoadTexture("images/ui/menu_background.png");
    screen->youDiedText = LoadTexture("images/ui/you_died_text.png");

    ButtonInit(&screen->retryButton, "images/buttons/retry_button.png", "images/buttons/retry_button_pressed.png",
               "images/buttons/retry_button_hover.png", (Vector2){0, 0});
    ButtonInit(&screen->quitButton, "images/buttons/quit_button.png", "images/buttons/quit_button_pressed.png",
               "images/buttons/quit_button_hover.png", (Vector2){0, 0});

    float centerX = GetScreenWidth() * MENU_FOCAL_X_RATIO;
    float centerY = GetScreenHeight() * 0.68f;
    float gap = 20.0f;

    // Retry button
    screen->retryButton.bounds.x = centerX - screen->retryButton.bounds.width / 2.0f;
    screen->retryButton.bounds.y = centerY - screen->retryButton.bounds.height / 2.0f;

    // Quit button
    screen->quitButton.bounds.x = centerX - screen->quitButton.bounds.width / 2.0f;
    screen->quitButton.bounds.y = screen->retryButton.bounds.y + screen->retryButton.bounds.height + gap;
}

DeathScreenAction DeathScreenUpdate(DeathScreen *screen) {
    if (ButtonUpdate(&screen->retryButton)) {
        return DEATH_SCREEN_RETRY;
    }

    if (ButtonUpdate(&screen->quitButton)) {
        return DEATH_SCREEN_QUIT;
    }

    return DEATH_SCREEN_NONE;
}

void DeathScreenDraw(DeathScreen *screen) {
    DrawTexture(screen->background, 0, 0, WHITE);

    float centerX = GetScreenWidth() / 2.0f;
    float textOffsetX = 30.0f;

    DrawTexture(screen->youDiedText, centerX - screen->youDiedText.width / 2.0f + textOffsetX,
                GetScreenHeight() * 0.12f, WHITE);

    ButtonDraw(&screen->retryButton);
    ButtonDraw(&screen->quitButton);
}

void DeathScreenUnload(DeathScreen *screen) {
    UnloadTexture(screen->background);
    UnloadTexture(screen->youDiedText);

    ButtonUnload(&screen->retryButton);
    ButtonUnload(&screen->quitButton);
}
