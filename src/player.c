#include "player.h"
#include <math.h>

#define PLAYER_DEFAULT_SPEED 150.0f
#define PLAYER_DEFAULT_SIZE 64.0f
#define PLAYER_DEFAULT_LIVES 3
#define PLAYER_DEFAULT_MAX_ENERGY 100.0f
#define PLAYER_HIT_DISABLE 3.0f
#define PLAYER_BLINK_INTERVAL 0.1f
#define PLAYER_ANIM_DURATION 0.05f

void Player_Init(Player_t *p, Vector2 startPos){
    if (!p) return;

    *p = (Player_t){0};
    p->position = startPos;
    p->speed = PLAYER_DEFAULT_SPEED;
    p->width = PLAYER_DEFAULT_SIZE;
    p->height = PLAYER_DEFAULT_SIZE;

    p->lives = PLAYER_DEFAULT_LIVES;
    p->energy = PLAYER_DEFAULT_MAX_ENERGY;
    p->maxEnergy = PLAYER_DEFAULT_MAX_ENERGY;

    p->controlDisabled = false;
    p->hitTimer = 0.0f;
    p->blinkTimer = 0.0f;
    p->visible = true;

    p->shootCooldown = 0.0f;

    p->animFrame = 0;
    p->animTimer = 0.0f;
    p->animFrameDuration = PLAYER_ANIM_DURATION;
}

static void Player_UpdateAnimation(Player_t *p, float deltaTime) {
    if(p->animFrameDuration <= 0.0f) return;

    p->animTimer += deltaTime;

    if (p->animTimer >= p->animFrameDuration) {
        p->animTimer -= p->animFrameDuration;
        p->animFrame = (p->animFrame + 1) % PLAYER_FRAME_COUNT;
    }
}

static void Player_UpdateHitState(Player_t *p, float deltaTime) {
    if (p->lives <= 0){
        p->visible = false;
        p->controlDisabled = true;
        return;
    }
    
    if (!p->controlDisabled){
        p->visible = true;
        p->blinkTimer = 0.0f;
        return;
    }

    p->hitTimer -= deltaTime;
    p->blinkTimer += deltaTime;

    if (p->blinkTimer >= PLAYER_BLINK_INTERVAL) {
        p->blinkTimer -= PLAYER_BLINK_INTERVAL;
        p->visible = !p->visible;
    }

    if (p->hitTimer <= 0.0f) {
        p->hitTimer = 0.0f;
        p->controlDisabled = false;
        p->visible = true;
        p->blinkTimer = 0.0f;
    }
}

static void Player_LoseLife(Player_t *p) {
    if (!p) return;

    if (p->lives > 0) {
        p->lives--;
    }
    
    if (p->lives > 0) {
        p->energy = p->maxEnergy;
    } else {
        p->energy = 0.0f;
    }
    p->controlDisabled = true;
    p->hitTimer = PLAYER_HIT_DISABLE;
    p->blinkTimer = 0.0f;
    p->visible = false;
}

static void Player_BoundsClamp(Player_t *p){
    float halfWidth = p->width * 0.5f;
    float halfHeight = p->height * 0.5f;

    if (p->position.x < halfWidth){
        p->position.x = halfWidth;
    }
    else if (p->position.x > (float)BASE_SCREEN_WIDTH - halfWidth){
        p->position.x = (float)BASE_SCREEN_WIDTH - halfWidth;
    }
    
    if (p->position.y < halfHeight){
        p->position.y = halfHeight;
    }
    else if (p->position.y > (float)GAMEPLAY_H - halfHeight){
        p->position.y = (float)GAMEPLAY_H - halfHeight;
    }
}

void Player_Update(Player_t *p, float deltaTime) {
    if (!p || deltaTime <= 0.0f) return;

    Player_UpdateAnimation(p, deltaTime);
    Player_UpdateHitState(p, deltaTime);

    if (p->shootCooldown > 0.0f) {
        p->shootCooldown -= deltaTime;
        if (p->shootCooldown < 0.0f) p->shootCooldown = 0.0f;
    }

    float moveX = 0.0f;
    float moveY = 0.0f;

    // Check movement if not disabled
    if (!p->controlDisabled) {
        if (IsKeyDown(KEY_W)) moveY -= 1.0f;
        if (IsKeyDown(KEY_S)) moveY += 1.0f;
        if (IsKeyDown(KEY_A)) moveX -= 1.0f;
        if (IsKeyDown(KEY_D)) moveX += 1.0f;
    }

    // Diagonal Normalization
    if (moveX != 0.0f && moveY != 0.0f) {
        float invSqrt2 = 1.0f / sqrtf(2.0f);
        moveX *= invSqrt2;
        moveY *= invSqrt2;
    }

    p->position.x += moveX * p->speed * deltaTime;
    p->position.y += moveY * p->speed * deltaTime;
    
    Player_BoundsClamp(p);
}

void Player_Draw(const Player_t *p, const RendererSystem_t *r){
    if (!p || !r || !r->loaded) return;
    if (!p->visible) return;

    SpriteId_t sprites[PLAYER_FRAME_COUNT] = {
        SPR_PLAYER_0,
        SPR_PLAYER_1,
        SPR_PLAYER_2
    };

    int index = p->animFrame;
    if (index < 0 || index >= PLAYER_FRAME_COUNT) index = 0;

    Renderer_DrawSprite(r, sprites[index], p->position, 1.0f, 0.0f, WHITE);
}

void Player_ApplyDamage(Player_t *p, float damage){
    if (!p || damage <= 0.0f || p->controlDisabled) return;

    p->energy -= damage;
    if (p->energy <= 0.0f){
        Player_LoseLife(p);
    }
}

void Player_Damage(Player_t *p){
    if (!p || p->controlDisabled) return;
    Player_ApplyDamage(p, p->energy);
}

Rectangle Player_GetHitBox(const Player_t *p) {
    if (!p) return (Rectangle){0.0f, 0.0f, 0.0f, 0.0f};

    return (Rectangle){
        p->position.x - p->width *0.5f,
        p->position.y - p->height *0.5f,
        p->width,
        p->height
    };
}