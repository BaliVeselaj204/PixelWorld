#include "ui/ui.h"
#include "raylib.h"

void UIInit(UI *ui) {
    ui->keyIcon = LoadTexture("images/key/key_spin_1.png");
}

void UIDraw(const UI *ui, const Player *player) {
    if (player->hasKey) {
        DrawTexture(ui->keyIcon, 30, 30, WHITE);
    }
}
void UIUnload(UI *ui) {
    UnloadTexture(ui->keyIcon);
}
