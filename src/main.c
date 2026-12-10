#include "raylib.h"
#include "renderer.h"
#include "player.h"
#include "bullet.h"
#include "enemy.h"
#include "collision.h"
#include "vfx.h"
#include "ui.h"
#include "sfx.h"

#define PLAYER_BULLET_SPEED 250.0f
#define PLAYER_BULLET_DAMAGE 25.0f
#define PLAYER_SHOOT_COOLDOWN 0.25f

static SfxSystem_t *sfxWrapper = NULL;

static void OnCollisionEvent(void *data, int vfxType, Vector2 position){
    Vfx_OnCollision(data, vfxType, position);

    if (vfxType == COLL_VFX_DESTROY){
        Sfx_Play(sfxWrapper, SFX_TYPE_DESTROY);
    }
    else {
        Sfx_Play(sfxWrapper, SFX_TYPE_BULLET);
    }
}

static void DrawGameOver(int screenW, int screenH){
    const char *text = "GAME OVER";
    const int fontSize = 48;
    int textW = MeasureText(text, fontSize);

    DrawText(text, (screenW - textW) * 0.5f, (screenH - fontSize) * 0.5f, fontSize, BLACK);
}

int main(void)
{
    // Initialization
    const float windowScale = 2.0f;
    const int screenWidth = (int)(BASE_SCREEN_WIDTH * windowScale);
    const int screenHeight = (int)(BASE_SCREEN_HEIGHT * windowScale);

    InitWindow(screenWidth, screenHeight, "1945");
    SetTargetFPS(60);

    const char *appDir = GetApplicationDirectory();
    ChangeDirectory(appDir);

    RendererSystem_t renderer = {0};
    if (!Renderer_Init(&renderer, "resources/1945_atlas.png", windowScale)) {
        CloseWindow();
        return 1; // Failed to initialize renderer
    }

    SfxSystem_t sfx = {0};
    if (!Sfx_Init(&sfx, "resources/audio/background.mp3", "resources/audio/snd_explosion1.wav", "resources/audio/snd_explosion2.wav")){
        TraceLog(LOG_WARNING, "Audio initialization failed");
    }
    Sfx_StartMusic(&sfx);
    sfxWrapper = &sfx;

    //Player Init
    Player_t player = {0};
    Player_Init(&player, (Vector2){BASE_SCREEN_WIDTH * 0.5f, GAMEPLAY_H * 0.8f});


    //Pools
    BulletPool_t bullets = {0};
    if (!BulletPool_Init(&bullets, BULLET_POOL_CAPACITY)) {
        BulletPool_Destroy(&bullets);
        Renderer_Unload(&renderer);
        CloseWindow();
        return 1;
    }

    EnemyPool_t enemies = {0};
    if(!EnemyPool_Init(&enemies, ENEMY_POOL_SIZE, ENEMY_MIN_SPAWN_TIME, ENEMY_MAX_SPAWN_TIME)){
        EnemyPool_Destroy(&enemies);
        BulletPool_Destroy(&bullets);
        Renderer_Unload(&renderer);
        CloseWindow();
        return 1;
    }

    VfxPool_t vfx = {0};
    if (!VfxPool_Init(&vfx, VFX_POOL_CAPACITY)){
        VfxPool_Destroy(&vfx);
        EnemyPool_Destroy(&enemies);
        BulletPool_Destroy(&bullets);
        Renderer_Unload(&renderer);
        CloseWindow();
        return 1;
    }

    UiSystem_t ui = {0};
    if (!Ui_Init(&ui, "resources/bottom.png")){
        VfxPool_Destroy(&vfx);
        EnemyPool_Destroy(&enemies);
        BulletPool_Destroy(&bullets);
        Renderer_Unload(&renderer);
        CloseWindow();
        return 1;
    }

    int score = 0;
    bool isGameOver = false;
    float gameOverTimer = 0.0f;

    // Main game loop
    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        // Update

        if (!isGameOver && player.lives <= 0){
            isGameOver = true;
            player.visible = false;
            player.controlDisabled = true;
            gameOverTimer = 0.0f;
        }

        if (isGameOver){
            gameOverTimer += deltaTime;
            if(gameOverTimer >= 5.0f){
                break;
            }
        }

        Renderer_UpdateLevel(&renderer, deltaTime);
        Player_Update(&player, deltaTime);

        if (!player.controlDisabled && IsKeyDown(KEY_SPACE) && player.shootCooldown <= 0.0f){
            Vector2 muzzlePos = (Vector2){
                player.position.x,
                player.position.y - player.height * 0.5f + 10.0f
            };
            Vector2 bulletVel = (Vector2){0.0f, -PLAYER_BULLET_SPEED};
            Vector2 hitSize = (Vector2){BULLET_COLLISION_SIZE, BULLET_COLLISION_SIZE};

            bool spawned = BulletPool_Spawn(&bullets, PLAYER_BULLET, muzzlePos, bulletVel, hitSize, PLAYER_BULLET_DAMAGE, SPR_BULLET);
            if (spawned) player.shootCooldown = PLAYER_SHOOT_COOLDOWN;
        }

        EnemyPool_Update(&enemies, &bullets, deltaTime);
        BulletPool_Update(&bullets, deltaTime);

        Collision_t collision = {
            .player = &player,
            .enemyPool = &enemies,
            .bulletPool = &bullets,
            .score = &score,
            .onVFX = OnCollisionEvent,
            .vfxData = &vfx
        };
        Collision_Update(&collision);

        VfxPool_Update(&vfx, deltaTime);
        Sfx_Update(&sfx);

        // Draw
        BeginDrawing();

            ClearBackground(BLUE);
            Renderer_DrawLevel(&renderer);
            EnemyPool_Draw(&enemies, &renderer);
            BulletPool_Draw(&bullets, &renderer);
            if (!isGameOver){
                Player_Draw(&player, &renderer);
            }
            VfxPool_Draw(&vfx, &renderer);
            Ui_Draw(&ui, &renderer, &player, score);
            if (isGameOver){
                DrawGameOver(screenWidth, screenHeight);
            }
        EndDrawing();
    }

    // De-Initialization
    VfxPool_Destroy(&vfx);
    EnemyPool_Destroy(&enemies);
    BulletPool_Destroy(&bullets);
    Renderer_Unload(&renderer);
    Ui_Unload(&ui);
    Sfx_Unload(&sfx);
    CloseWindow();        // Close window and OpenGL context

    return 0;
}