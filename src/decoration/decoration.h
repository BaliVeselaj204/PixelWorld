#ifndef DECORATION_H
#define DECORATION_H

#include "raylib.h"

typedef struct {
    Texture2D texture;
    Vector2 position;
} Decoration;

void DecorationInit(Decoration *decoration, const char *texturePath, Vector2 position);
void DecorationDraw(const Decoration *decoration);
void DecorationUnload(Decoration *decoration);

#endif
