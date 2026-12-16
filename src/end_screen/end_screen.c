#include "end_screen/end_screen.h"
#include "button/button.h"
#include "config/layout.h"
#include "raylib.h"
#include <stdlib.h>

void EndScreenInit(EndScreen *screen) {
    screen->background = LoadTexture("images/ui/menu_background.png");

    screen->font = LoadFontEx("fonts/PressStart2P-Regular.ttf", 100, NULL, 0);
    ButtonInit(&screen->menuButton, "images/buttons/menu_button.png", "images/buttons/menu_button_pressed.png",
               "images/buttons/menu_button_hover.png", (Vector2){0, 0});

    float centerX = GetScreenWidth() * MENU_FOCAL_X_RATIO;
    float centerY = GetScreenHeight() * 0.68f;

    screen->menuButton.bounds.x = centerX - screen->menuButton.bounds.width / 2.0f;
    screen->menuButton.bounds.y = centerY - screen->menuButton.bounds.height / 2.0f;
}
EndScreenAction EndScreenUpdate(EndScreen *screen) {
    if (ButtonUpdate(&screen->menuButton)) {
        return END_SCREEN_MENU;
    }

    return END_SCREEN_NONE;
}
void EndScreenDraw(EndScreen *screen) {
    DrawTexture(screen->background, 0, 0, WHITE);

    const char *title = "The End";
    const char *subtitle = "Well Done, Adventurer";

    float centerX = GetScreenWidth() / 2.0f;
    float titleFontSize = 100.0f;
    float subtitleFontSize = 42.0f;
    float spacing = 2.0f;

    Vector2 titleSize = MeasureTextEx(screen->font, title, titleFontSize, spacing);
    Vector2 subtitleSize = MeasureTextEx(screen->font, subtitle, subtitleFontSize, spacing);

    float titleX = centerX - titleSize.x / 2.0f;
    float subtitleX = centerX - subtitleSize.x / 2.0f;

    float titleY = GetScreenHeight() * 0.22f;
    float subtitleY = titleY + titleSize.y + 35.0f;
    float buttonY = GetScreenHeight() * 0.75f;

    DrawTextEx(screen->font, title, (Vector2){centerX - titleSize.x / 2.0f, titleY}, titleFontSize, spacing, WHITE);
    DrawTextEx(screen->font, subtitle, (Vector2){centerX - subtitleSize.x / 2.0f, subtitleY}, subtitleFontSize, spacing,
               WHITE);

    screen->menuButton.bounds.y = buttonY - screen->menuButton.bounds.height / 2.0f;

    ButtonDraw(&screen->menuButton);
}
void EndScreenUnload(EndScreen *screen) {
    UnloadTexture(screen->background);
    UnloadFont(screen->font);
    ButtonUnload(&screen->menuButton);
}
