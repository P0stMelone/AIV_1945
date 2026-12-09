#ifndef RENDERER_H
#define RENDERER_H

#include <stdbool.h>
#include "raylib.h"

#define BASE_SCREEN_WIDTH 640
#define BASE_SCREEN_HEIGHT 480
#define GAME_HUD_HEIGHT 64
#define GAMEPLAY_H (BASE_SCREEN_HEIGHT - GAME_HUD_HEIGHT)

#define SEA_TILE_SIZE 32
#define MAX_ISLAND_PROPS 6

typedef enum SpriteId{
    SPR_SEA_TILE = 0,
    SPR_ISLAND_0,
    SPR_ISLAND_1,
    SPR_ISLAND_2,
    SPR_PLAYER_0,
    SPR_PLAYER_1,
    SPR_PLAYER_2,
    SPR_BULLET,
    SPR_ENEMY_0,

    //VFX hit
    SPR_VFX_HIT_0,
    SPR_VFX_HIT_1,
    SPR_VFX_HIT_2,
    SPR_VFX_HIT_3,
    SPR_VFX_HIT_4,
    SPR_VFX_HIT_5,

    //VFX Destroy
    SPR_VFX_DESTROY_0,
    SPR_VFX_DESTROY_1,
    SPR_VFX_DESTROY_2,
    SPR_VFX_DESTROY_3,
    SPR_VFX_DESTROY_4,
    SPR_VFX_DESTROY_5,
    SPR_VFX_DESTROY_6,

    SPR_LIFE,
    LAST
} SpriteId_t;

typedef struct IslandProp{
    bool active;
    SpriteId_t sprite;
    float x;
    float y;
    float speed;
} IslandProp_t;

typedef struct RendererSystem {
    Texture2D atlas;
    Rectangle rects[LAST];
    bool loaded;
    float scale;
    float seaScrollY;
    float islandSpawnTimer;
    IslandProp_t islands[MAX_ISLAND_PROPS];
} RendererSystem_t;

bool Renderer_Init(RendererSystem_t *r, const char *atlasPath, float scale);
void Renderer_Unload(RendererSystem_t *r);

// Helper to calculate the rectangle from (col, row) and dimensions (w, h) with margins and spacing
Rectangle Renderer_MakeRect(float x, float y, float w, float h);
Rectangle Renderer_CalculateRect(int col, int row, int w, int h, int startX, int startY, int spacing);

//Get or Set the Rectanghe of a SpriteId
void Renderer_SetSpriteRect(RendererSystem_t *r, SpriteId_t spriteId, Rectangle srcRect);
Rectangle Renderer_GetSpriteRect(const RendererSystem_t *r, SpriteId_t spriteId);

// Draw a sprite with his size + scale if needed
void Renderer_DrawSprite(const RendererSystem_t *r, SpriteId_t spriteId, Vector2 centerPos, float scale, float rotation, Color color);


void Renderer_UpdateLevel(RendererSystem_t *r, float deltaTime);
void Renderer_DrawLevel(RendererSystem_t *r);

//TODO: Draw UI elements (score, lives, etc)

#endif // RENDERER_H