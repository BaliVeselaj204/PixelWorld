#include "player/player.h"
#include "config/physics_config.h"
#include "raylib.h"
#include "world/world.h"

void PlayerInit(Player *player) {
    player->position = (Vector2){100.0f, 600.0f};
    player->speed = 90.0f;

    player->idleTexture = LoadTexture("images/player/idle.png");

    player->collision.bounds =
        (Rectangle){player->position.x + PLAYER_COLLISION_OFFSET_X, player->position.y + PLAYER_COLLISION_OFFSET_Y,
                    PLAYER_COLLISION_WIDTH, PLAYER_COLLISION_HEIGHT};

    player->collision.previousBounds = player->collision.bounds;

    for (int i = 0; i < PLAYER_DEATH_FRAMES; i++) {
        player->deathRight[i] = LoadTexture(TextFormat("images/player/death_right_%d.png", i + 1));
        player->deathLeft[i] = LoadTexture(TextFormat("images/player/death_left_%d.png", i + 1));
    }

    for (int i = 0; i < PLAYER_WALK_FRAMES; i++) {
        player->walkRight[i] = LoadTexture(TextFormat("images/player/walk_right_%d.png", i + 1));
        player->walkLeft[i] = LoadTexture(TextFormat("images/player/walk_left_%d.png", i + 1));
    }
    player->jumpRight = LoadTexture("images/player/jump_right.png");
    player->jumpLeft = LoadTexture("images/player/jump_left.png");

    player->state = PLAYER_ALIVE;
    player->velocity = (Vector2){0.0f, 0.0f};
    player->currentFrame = 0;
    player->frameTimer = 0.0f;
    player->frameSpeed = 0.12f;
    player->hasKey = false;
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

    for (int i = 0; i < PLAYER_DEATH_FRAMES; i++) {
        UnloadTexture(player->deathRight[i]);
        UnloadTexture(player->deathLeft[i]);
    }
}

void PlayerDraw(Player *player) {
    // Draw death animation
    if (player->state == PLAYER_DYING || player->state == PLAYER_DEAD) {
        if (player->direction == PLAYER_FACING_RIGHT) {
            DrawTexture(player->deathRight[player->currentFrame], (int)player->position.x, (int)player->position.y,
                        WHITE);
        } else {
            DrawTexture(player->deathLeft[player->currentFrame], (int)player->position.x, (int)player->position.y,
                        WHITE);
        }
        return;
    }

    // Draw player movements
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

    // DrawRectangleLinesEx(player->collision.bounds, 2.0f, GREEN);
}

static void PlayerUpdateBounds(Player *player) {
    player->collision.bounds.x = player->position.x + PLAYER_COLLISION_OFFSET_X;
    player->collision.bounds.y = player->position.y + PLAYER_COLLISION_OFFSET_Y;

    player->collision.bounds.width = PLAYER_COLLISION_WIDTH;
    player->collision.bounds.height = PLAYER_COLLISION_HEIGHT;
}

static void PlayerUpdatePhysics(Player *player, const World *world, float deltaTime) {
    player->collision.previousBounds = player->collision.bounds;

    // Horizontal movement and collision resolution.
    float movementX = 0.0f;

    if (IsKeyDown(KEY_RIGHT)) {
        movementX = player->speed * deltaTime;
        player->direction = PLAYER_FACING_RIGHT;
        player->moving = true;
    } else if (IsKeyDown(KEY_LEFT)) {
        movementX = -player->speed * deltaTime;
        player->direction = PLAYER_FACING_LEFT;
        player->moving = true;
    } else {
        player->moving = false;
    }

    player->position.x += movementX;
    PlayerUpdateBounds(player);

    Rectangle collisionSurface;

    if (WorldCheckCollision(world, &player->collision, &collisionSurface)) {
        if (movementX > 0.0f) {
            player->position.x = collisionSurface.x - player->collision.bounds.width - PLAYER_COLLISION_OFFSET_X;
        } else if (movementX < 0.0f) {
            player->position.x = collisionSurface.x + collisionSurface.width - PLAYER_COLLISION_OFFSET_X;
        }

        PlayerUpdateBounds(player);
    }

    // Vertical movement and collision resolution.

    player->velocity.y += GRAVITY * deltaTime;

    if (IsKeyPressed(KEY_UP) && player->onGround) {
        player->velocity.y = -JUMP_FORCE;
        player->onGround = false;
    }

    player->position.y += player->velocity.y * deltaTime;
    PlayerUpdateBounds(player);

    if (WorldCheckCollision(world, &player->collision, &collisionSurface)) {
        float previousBottom = player->collision.previousBounds.y + player->collision.previousBounds.height;

        float previousTop = player->collision.previousBounds.y;

        float currentBottom = player->collision.bounds.y + player->collision.bounds.height;

        float surfaceBottom = collisionSurface.y + collisionSurface.height;

        // Landing on top.
        if (player->velocity.y > 0.0f && previousBottom <= collisionSurface.y) {

            player->position.y = collisionSurface.y - PLAYER_COLLISION_OFFSET_Y - PLAYER_COLLISION_HEIGHT;

            player->velocity.y = 0.0f;
            player->onGround = true;
        }
        // Hitting the underside.
        else if (player->velocity.y < 0.0f && previousTop >= surfaceBottom) {

            player->position.y = surfaceBottom - PLAYER_COLLISION_OFFSET_Y;
            player->velocity.y = 0.0f;
        }

        PlayerUpdateBounds(player);
    } else {
        player->onGround = false;
    }
}

void PlayerUpdate(Player *player, const World *world, float deltaTime) {
    player->collision.previousBounds = player->collision.bounds;

    // Death animation handling
    if (player->state == PLAYER_DYING) {
        PlayerUpdatePhysics(player, world, deltaTime);

        // Death animation
        player->frameTimer += deltaTime;

        if (player->frameTimer >= player->frameSpeed) {
            player->frameTimer -= player->frameSpeed;
            player->currentFrame++;

            if (player->currentFrame >= PLAYER_DEATH_FRAMES) {
                player->currentFrame = PLAYER_DEATH_FRAMES - 1;
                player->state = PLAYER_DEAD;
            }
        }

        return;
    }

    if (player->state == PLAYER_DEAD) {
        return;
    }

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

    PlayerUpdatePhysics(player, world, deltaTime);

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

    // Synchronize collision bounds with the final player position.
    PlayerUpdateBounds(player);
}

void PlayerDie(Player *player) {
    if (player->state != PLAYER_ALIVE) {
        return;
    }

    player->state = PLAYER_DYING;
    player->currentFrame = 0;
    player->frameTimer = 0.0f;
    player->velocity = (Vector2){0.0f, 0.0f};
    player->moving = false;
}
