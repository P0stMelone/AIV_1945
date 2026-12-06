#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>
#include "raylib.h"
#include "renderer.h"

#define PLAYER_FRAME_COUNT 3

typedef struct Player {
    Vector2 position;
    float speed;
    float width;
    float height;

    int lives;
    float energy;
    float maxEnergy;

    bool controlDisabled;
    float hitTimer;
    float blinkTimer;
    bool visible;

    float shootCooldown;

    int animFrame; // Current frame
    float animTimer; // Accumulator
    float animFrameDuration; // Duration of each frame
} Player_t;

void Player_Init(Player_t *p, Vector2 startPos);
void Player_Update(Player_t *p, float deltaTime);
void Player_Draw(const Player_t *p, const RendererSystem_t *r);
void Player_ApplyDamage(Player_t *p, float damage);
void Player_Damage(Player_t *p);
Rectangle Player_GetHitBox(const Player_t *p);

#endif // PLAYER_H