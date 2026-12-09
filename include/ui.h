#ifndef UI_H
#define UI_H

#include <stdbool.h>
#include "raylib.h"
#include "renderer.h"
#include "player.h"

typedef struct HudLayout {
    Rectangle energyBar;
    Vector2 livesStartPos;
    float lifeIconScale;
    float lifeIconSpacing;
    Vector2 scorePos;
    int scoreFontSize;
}HudLayout_t;

typedef struct UiSystem {
    Texture2D texture;
    bool loaded;
    HudLayout_t layout;
} UiSystem_t;

bool Ui_Init(UiSystem_t *ui, const char *uiTexturePath);
void Ui_Unload(UiSystem_t *ui);
void Ui_Draw(const UiSystem_t *ui, const RendererSystem_t *r, const Player_t *p, int score);

#endif // UI_H