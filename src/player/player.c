#include "player/player.h"
#include "raylib.h"

void PlayerInit(Player *player) {
    player->position = (Vector2){100.0f, 700.0f};
    player->speed = 250.0f;

    player->idleTexture = LoadTexture("resources/images/player/idle.png");
    for (int i = 0; i < PLAYER_WALK_FRAMES; i++) {
        player->walkRight[i] = LoadTexture(TextFormat("resources/images/player/walk_right_%d.png", i + 1));
        player->walkLeft[i] = LoadTexture(TextFormat("resources/images/player/walk_left_%d.png", i + 1));
    }

    player->currentFrame = 0;
    player->frameTimer = 0.0f;
    player->frameSpeed = 0.12f;
    player->moving = false;
    player->direction = PLAYER_FACING_RIGHT;
}

void PlayerUnload(Player *player) {
    UnloadTexture(player->idleTexture);

    for (int i = 0; i < PLAYER_WALK_FRAMES; i++) {
        UnloadTexture(player->walkRight[i]);
        UnloadTexture(player->walkLeft[i]);
    }
}

void PlayerDraw(Player *player) {
    if (player->moving) {
        if (player->direction == PLAYER_FACING_RIGHT) {
            DrawTexture(player->walkRight[player->currentFrame], (int)player->position.x, (int)player->position.y,
                        WHITE);
        } else {
            DrawTexture(player->walkLeft[player->currentFrame], (int)player->position.x, (int)player->position.y,
                        WHITE);
        }
    } else {
        DrawTexture(player->idleTexture, (int)player->position.x, (int)player->position.y, WHITE);
    }
}

void PlayerUpdate(Player *player, float deltaTime) {
    player->moving = false;

    if (IsKeyDown(KEY_RIGHT)) {
        player->moving = true;
        player->direction = PLAYER_FACING_RIGHT;
        player->position.x += player->speed * deltaTime;
    } else if (IsKeyDown(KEY_LEFT)) {
        player->moving = true;
        player->direction = PLAYER_FACING_LEFT;
        player->position.x -= player->speed * deltaTime;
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
