#ifndef PLAYER_H
#define PLAYER_H

#include "collision/collision.h"
#include "raylib.h"
#include "world/world.h"

#define PLAYER_WALK_FRAMES 6
#define PLAYER_DEATH_FRAMES 7

#define GRAVITY 1200.0f
#define JUMP_FORCE 550.0f

#define PLAYER_COLLISION_OFFSET_X 18.0f
#define PLAYER_COLLISION_WIDTH 60.0f

typedef enum {
    PLAYER_FACING_RIGHT,
    PLAYER_FACING_LEFT
} PlayerDirection;

typedef enum {
    PLAYER_ALIVE,
    PLAYER_DYING,
    PLAYER_DEAD
} PlayerState;

typedef struct {
    Vector2 position;
    Vector2 velocity;

    CollisionObject collision;

    float speed;

    Texture2D idleTexture;
    Texture2D walkRight[PLAYER_WALK_FRAMES];
    Texture2D walkLeft[PLAYER_WALK_FRAMES];
    Texture2D deathRight[PLAYER_DEATH_FRAMES];
    Texture2D deathLeft[PLAYER_DEATH_FRAMES];
    Texture2D jumpRight;
    Texture2D jumpLeft;

    PlayerDirection direction;
    PlayerState state;

    int currentFrame;
    float frameTimer;
    float frameSpeed;

    bool onGround;
    bool moving;
} Player;

void PlayerInit(Player *player);
void PlayerUpdate(Player *player, const World *world, float deltaTime);
void PlayerDraw(Player *player);
void PlayerUnload(Player *player);
void PlayerDie(Player *player);

#endif
