#include "decoration/decoration.h"

void DecorationInit(Decoration *decoration, const char *texturePath, Vector2 position) {
    decoration->texture = LoadTexture(texturePath);
    decoration->position = position;
}

void DecorationDraw(const Decoration *decoration) {
    DrawTexture(decoration->texture, decoration->position.x, decoration->position.y, WHITE);
}

void DecorationUnload(Decoration *decoration) {
    UnloadTexture(decoration->texture);
}
