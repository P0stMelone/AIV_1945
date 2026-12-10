#include "ui.h"
#include <stdio.h>

static float Clamp01(float value){
    if (value < 0.0f) return 0.0f;
    if (value > 1.0f) return 1.0f;
    return value;
}

bool Ui_Init(UiSystem_t *ui, const char *uiTexturePath){
    if (!ui || !uiTexturePath) return false;

    *ui = (UiSystem_t){0};
    ui->texture = LoadTexture(uiTexturePath);
    if (ui->texture.id == 0) return false;

    ui->layout = (HudLayout_t){
        .energyBar = { 12.0, (float)GAMEPLAY_H + 38.0f, 126.0f, 8.0f},
        .livesStartPos = { 24.0f, (float)GAMEPLAY_H + 24.0f},
        .lifeIconScale = 0.75f,
        .lifeIconSpacing = 24.0f,
        .scorePos = { 215.0f, (float)GAMEPLAY_H + 34.0f},
        .scoreFontSize = 18
    };

    ui->loaded = true;
    return  true;
}

void Ui_Unload(UiSystem_t *ui){
    if (!ui) return;

    if (ui->loaded){
        UnloadTexture(ui->texture);
        ui->texture = (Texture2D){0};
        ui->loaded = false;
    }
}

void Ui_Draw(const UiSystem_t *ui, const RendererSystem_t *r, const Player_t *p, int score){
    if (!ui || !ui->loaded || !r->loaded || !p) return;
    
    float scale = r->scale;
    const HudLayout_t *layout = &ui->layout;

    Rectangle rect = {0.0f, 0.0f, (float)ui->texture.width, (float)ui->texture.height};
    Rectangle destination = {
        0.0f,
        (float)GAMEPLAY_H * scale,
        (float)BASE_SCREEN_WIDTH * scale,
        (float)GAME_HUD_HEIGHT * scale
    };
    DrawTexturePro(ui->texture, rect, destination, (Vector2){0.0f,0.0f}, 0.0f, WHITE);

    int lives = (p->lives > 0) ? p->lives : 0;
    for (int i = 0; i < lives; ++i){
        Vector2 lifePos = {
            layout->livesStartPos.x + (float)i * layout->lifeIconSpacing,
            layout->livesStartPos.y
        };
        Renderer_DrawSprite(r, SPR_LIFE, lifePos, layout->lifeIconScale, 0.0f, WHITE);
    }

    float maxE = (p->maxEnergy > 0.0f) ? p->maxEnergy : 100.0f;
    float currentE = Clamp01(p->energy / maxE);

    Color barColor = GREEN;
    if (currentE <= 0.25f) {
        barColor = RED;
    }
    else if (currentE <= 0.5f){
        barColor = ORANGE;
    }

    float fillWidthPx = (layout->energyBar.width * currentE) * scale;
    if (fillWidthPx > 0.0){
        DrawRectangle(
            (int)(layout->energyBar.x * scale),
            (int)(layout->energyBar.y * scale),
            (int)fillWidthPx,
            (int)(layout->energyBar.height * scale),
            barColor
        );
    }

    int fontPx = (int)((float)layout->scoreFontSize * scale);
    if (fontPx < 8) fontPx = 8;
    const char *scoreText = TextFormat("%06d", score < 0 ? 0 : score);
    int textWidthPx = MeasureText(scoreText, fontPx);

    int scoreX = (int)(layout->scorePos.x * scale) - (textWidthPx / 2);
    int scoreY = (int)(layout->scorePos.y * scale);

    DrawText(scoreText, scoreX + (int)(1.0f * scale), scoreY + (int)(1.0f * scale), fontPx, BLACK);
    DrawText(scoreText, scoreX, scoreY, fontPx, GOLD);
}