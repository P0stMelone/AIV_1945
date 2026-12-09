#include "renderer.h"

Rectangle Renderer_MakeRect(float x, float y, float w, float h) {
    return (Rectangle){x, y, w, h};
}

Rectangle Renderer_CalculateRect(int col, int row, int w, int h, int startX, int startY, int spacing) {
    return (Rectangle){
        .x = startX + col * (w + spacing),
        .y = startY + row * (h + spacing),
        .width = (float)w,
        .height = (float)h
    };
}

static void Renderer_InitAtlasLayout(RendererSystem_t *r) {

    // Sea and island tiles
    r->rects[SPR_SEA_TILE] = Renderer_MakeRect(268.0f, 367.0f, 32.0f, 32.0f);
    r->rects[SPR_ISLAND_0] = Renderer_MakeRect(103.0f, 499.0f, 64.0f, 64.0f);
    r->rects[SPR_ISLAND_1] = Renderer_MakeRect(168.0f, 499.0f, 64.0f, 64.0f);
    r->rects[SPR_ISLAND_2] = Renderer_MakeRect(233.0f, 499.0f, 64.0f, 64.0f);
    r->rects[SPR_PLAYER_0] = Renderer_MakeRect(4.0f, 400.0f, 64.0f, 64.0f);
    r->rects[SPR_PLAYER_1] = Renderer_MakeRect(70.0f, 400.0f, 64.0f, 64.0f);
    r->rects[SPR_PLAYER_2] = Renderer_MakeRect(136.0f, 400.0f, 64.0f, 64.0f);
    r->rects[SPR_BULLET] = Renderer_MakeRect(268.0f, 169.0f, 32.0f, 32.0f);
    r->rects[SPR_ENEMY_0] = Renderer_MakeRect(4.0f, 4.0f, 32.0f, 32.0f);
    
    //VFX hit
    r->rects[SPR_VFX_HIT_0] = Renderer_MakeRect(70.0f, 169.0f, 32.0f, 32.0f);
    r->rects[SPR_VFX_HIT_1] = Renderer_MakeRect(103.0f, 169.0f, 32.0f, 32.0f);
    r->rects[SPR_VFX_HIT_2] = Renderer_MakeRect(136.0f, 169.0f, 32.0f, 32.0f);
    r->rects[SPR_VFX_HIT_3] = Renderer_MakeRect(169.0f, 169.0f, 32.0f, 32.0f);
    r->rects[SPR_VFX_HIT_4] = Renderer_MakeRect(202.0f, 169.0f, 32.0f, 32.0f);
    r->rects[SPR_VFX_HIT_5] = Renderer_MakeRect(235.0f, 169.0f, 32.0f, 32.0f);
    
    //VFX destroy
    r->rects[SPR_VFX_DESTROY_0] = Renderer_MakeRect(4.0f, 301.0f, 64.0f, 64.0f);
    r->rects[SPR_VFX_DESTROY_1] = Renderer_MakeRect(70.0f, 301.0f, 64.0f, 64.0f);
    r->rects[SPR_VFX_DESTROY_2] = Renderer_MakeRect(136.0f, 301.0f, 64.0f, 64.0f);
    r->rects[SPR_VFX_DESTROY_3] = Renderer_MakeRect(202.0f, 301.0f, 64.0f, 64.0f);
    r->rects[SPR_VFX_DESTROY_4] = Renderer_MakeRect(268.0f, 301.0f, 64.0f, 64.0f);
    r->rects[SPR_VFX_DESTROY_5] = Renderer_MakeRect(334.0f, 301.0f, 64.0f, 64.0f);
    r->rects[SPR_VFX_DESTROY_6] = Renderer_MakeRect(400.0f, 301.0f, 64.0f, 64.0f);
    
    r->rects[SPR_LIFE] = Renderer_MakeRect(136.0f, 202.0f, 32.0f, 32.0f);

}

bool Renderer_Init(RendererSystem_t *r, const char *atlasPath, float scale) {
    if (!r || !atlasPath || scale <= 0.0f) return false;

    *r = (RendererSystem_t){0}; // Zero-initialize the struct
    r->scale = scale;
    r->islandSpawnTimer = 5.0f; // Initial spawn timer for islands
    
    r->atlas = LoadTexture(atlasPath);
    if (r->atlas.id == 0) return false; // Failed to load texture

    Renderer_InitAtlasLayout(r);
    r->loaded = true;
    return true;
}

void Renderer_Unload(RendererSystem_t *r) {
    if (!r) return;

    if (r->loaded) {
        UnloadTexture(r->atlas);
        r->atlas = (Texture2D){0};
        r->loaded = false;
    }
}

void Renderer_SetSpriteRect(RendererSystem_t *r, SpriteId_t spriteId, Rectangle srcRect) {
    if (!r || spriteId < 0 || spriteId >= LAST) return;
    r->rects[spriteId] = srcRect;
}

Rectangle Renderer_GetSpriteRect(const RendererSystem_t *r, SpriteId_t spriteId) {
    if (!r || !r->loaded || spriteId < 0 || spriteId >= LAST)
    {
        return (Rectangle){0.0f, 0.0f, 0.0f, 0.0f};
    }
    return r->rects[spriteId];
}

void Renderer_DrawSprite(const RendererSystem_t *r, SpriteId_t spriteId, Vector2 centerPos, float scale, float rotation, Color color) {
    if(!r || !r->loaded) return;

    Rectangle srcRect = Renderer_GetSpriteRect(r, spriteId);
    float totalScale = r->scale * scale;

    // Use the size of the sprite * the scale
    float width = srcRect.width * totalScale;
    float height = srcRect.height * totalScale;

    Rectangle destRect = {centerPos.x * r->scale, centerPos.y * r->scale, width, height};
    Vector2 origin = {width * 0.5f, height * 0.5f}; // Center of the sprite

    DrawTexturePro(r->atlas, srcRect, destRect, origin, rotation, color);
}

void Renderer_UpdateLevel(RendererSystem_t *r, float deltaTime) {
    if(!r || !r->loaded) return;
    
    const float scrollSpeed = 100.0f;
    r->seaScrollY += scrollSpeed * deltaTime;
    if (r->seaScrollY >= (float)(SEA_TILE_SIZE)) {
        r->seaScrollY -= (float)(SEA_TILE_SIZE);
    }

    r->islandSpawnTimer -= deltaTime;
    if (r->islandSpawnTimer <= 0.0f) {
        r->islandSpawnTimer = (float)GetRandomValue(3, 7); // Reset spawn timer to a random value between 3 and 7 seconds
        for (int i = 0; i < MAX_ISLAND_PROPS; ++i) {
            if (!r->islands[i].active) {
                SpriteId_t randomChoice[3] = {SPR_ISLAND_0, SPR_ISLAND_1, SPR_ISLAND_2};
                r->islands[i].active = true;
                r->islands[i].sprite = randomChoice[GetRandomValue(0, 2)];
                r->islands[i].x = (float)GetRandomValue(0, BASE_SCREEN_WIDTH - 32);
                r->islands[i].y = -64.0f; // Start above the screen
                r->islands[i].speed = scrollSpeed; // Random speed between 50 and 100
                break;
            }
        }
    }

    for (int i = 0; i < MAX_ISLAND_PROPS; ++i){
        if (r->islands[i].active) {
            r->islands[i].y += r->islands[i].speed * deltaTime;
            if (r->islands[i].y > (float)GAMEPLAY_H + 64.0f) { // If the island goes off-screen
                r->islands[i].active = false; // Deactivate island when it goes off-screen
            }
        }
    }
}

void Renderer_DrawLevel(RendererSystem_t *r){
    if (!r || !r->loaded) return;

    Rectangle seaRect = Renderer_GetSpriteRect(r, SPR_SEA_TILE);
    float tileStep = (float)SEA_TILE_SIZE * r->scale;
    float PlayAreaHeightPx = (float)GAMEPLAY_H * r->scale;
    float screenWidthPx = (float)BASE_SCREEN_WIDTH * r->scale;
    float ScrollOffsetPx = r->seaScrollY * r->scale;

    Vector2 origin = {0.0f, 0.0f};

    for (float y = ScrollOffsetPx - tileStep; y < PlayAreaHeightPx + tileStep; y += tileStep) {
        for (float x = 0.0f; x < screenWidthPx; x += tileStep) {
            Rectangle dest = {x, y, tileStep, tileStep};
            DrawTexturePro(r->atlas, seaRect, dest, origin, 0.0f, WHITE);
        }
    }

    // Draw islands
    for (int i = 0; i < MAX_ISLAND_PROPS; ++i) {
        if (r->islands[i].active) {
            Renderer_DrawSprite(r, r->islands[i].sprite, (Vector2){r->islands[i].x, r->islands[i].y}, 1.0f, 0.0f, WHITE);
        }
    }
}

    