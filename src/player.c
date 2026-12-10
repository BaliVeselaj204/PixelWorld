#include "player.h"
#include "raylib.h"

void PlayerInit(Player *player) {
    player->position = (Vector2){200.0f, 300.0f};
    player->speed = 250.0f;

    player->idleTexture = LoadTexture("resources/images/player/standing.png");
    for (int i = 0; i < PLAYER_WALK_FRAMES; i++) {
        player->walkRight[i] = LoadTexture(TextFormat("resources/images/player/r%d.png", i + 1));
    }

    player->currentFrame = 0;
    player->frameTimer = 0.0f;
    player->frameSpeed = 0.12f;
    player->moving = false;
}

void PlayerUnload(Player *player) {
    UnloadTexture(player->idleTexture);

    for (int i = 0; i < PLAYER_WALK_FRAMES; i++) {
        UnloadTexture(player->walkRight[i]);
    }
}

void PlayerDraw(Player *player) {
    if (player->moving) {
        DrawTexture(player->walkRight[player->currentFrame], (int)player->position.x, (int)player->position.y, WHITE);
    } else {
        DrawTexture(player->idleTexture, (int)player->position.x, (int)player->position.y, WHITE);
    }
}

void PlayerUpdate(Player *player, float deltaTime) {
    player->moving = false;

    if (IsKeyDown(KEY_RIGHT)) {
        player->moving = true;
        player->position.x += player->speed * deltaTime;
    }

    if (player->moving) {
        player->frameTimer += deltaTime;
        if (player->frameTimer >= player->frameSpeed) {
            player->currentFrame = (player->currentFrame + 1) % PLAYER_WALK_FRAMES;
            player->frameTimer -= player->frameSpeed;
        }
    } else {
        player->currentFrame = 0;
        player->frameTimer = 0.0f;
    }
}
