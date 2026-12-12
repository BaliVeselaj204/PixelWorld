#include "player/player.h"
#include "raylib.h"

#define GRAVITY 1200.0f
#define JUMP_FORCE 550.0f

void PlayerInit(Player *player) {
    player->position = (Vector2){100.0f, 600.0f};
    player->speed = 250.0f;

    player->idleTexture = LoadTexture("images/player/idle.png");

    player->bounds = (Rectangle){player->position.x, player->position.y, (float)player->idleTexture.width,
                                 (float)player->idleTexture.height};

    for (int i = 0; i < PLAYER_WALK_FRAMES; i++) {
        player->walkRight[i] = LoadTexture(TextFormat("images/player/walk_right_%d.png", i + 1));
        player->walkLeft[i] = LoadTexture(TextFormat("images/player/walk_left_%d.png", i + 1));
    }
    player->jumpRight = LoadTexture("images/player/jump_right.png");
    player->jumpLeft = LoadTexture("images/player/jump_left.png");

    player->velocity = (Vector2){0.0f, 0.0f};
    player->currentFrame = 0;
    player->frameTimer = 0.0f;
    player->frameSpeed = 0.12f;
    player->moving = false;
    player->onGround = true;
    player->direction = PLAYER_FACING_RIGHT;
}

void PlayerUnload(Player *player) {
    UnloadTexture(player->idleTexture);
    UnloadTexture(player->jumpRight);
    UnloadTexture(player->jumpLeft);

    for (int i = 0; i < PLAYER_WALK_FRAMES; i++) {
        UnloadTexture(player->walkRight[i]);
        UnloadTexture(player->walkLeft[i]);
    }
}

void PlayerDraw(Player *player) {
    if (!player->onGround && player->moving) {
        if (player->direction == PLAYER_FACING_RIGHT) {
            DrawTexture(player->jumpRight, (int)player->position.x, (int)player->position.y, WHITE);
        } else {
            DrawTexture(player->jumpLeft, (int)player->position.x, (int)player->position.y, WHITE);
        }
    } else if (player->moving && player->onGround) {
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

static void PlayerUpdateBounds(Player *player) {
    player->bounds.x = player->position.x;
    player->bounds.y = player->position.y;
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

    if (IsKeyPressed(KEY_UP) && player->onGround) {
        player->velocity.y = -JUMP_FORCE;
        player->onGround = false;
    }
    player->velocity.y += GRAVITY * deltaTime;
    player->position.y += player->velocity.y * deltaTime;

    if (player->position.y >= 600.0f) {
        player->position.y = 600.0f;
        player->velocity.y = 0.0f;
        player->onGround = true;
    }

    if (player->moving && player->onGround) {
        player->frameTimer += deltaTime;
        if (player->frameTimer >= player->frameSpeed) {
            player->currentFrame = (player->currentFrame + 1) % PLAYER_WALK_FRAMES;
            player->frameTimer -= player->frameSpeed;
        }
    } else {
        player->currentFrame = 0;
        player->frameTimer = 0.0f;
    }

    float playerWidth = (float)player->idleTexture.width;
    if (player->position.x < 0.0f) {
        player->position.x = 0.0f;
    } else if (player->position.x + playerWidth > GetScreenWidth()) {
        player->position.x = GetScreenWidth() - playerWidth;
    }

    PlayerUpdateBounds(player);
}
