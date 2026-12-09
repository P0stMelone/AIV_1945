#include "raylib.h"
#include "renderer.h"
#include "player.h"
#include "bullet.h"
#include "enemy.h"
#include "collision.h"
#include "vfx.h"
#include "ui.h"

#define PLAYER_BULLET_SPEED 250.0f
#define PLAYER_BULLET_DAMAGE 25.0f
#define PLAYER_SHOOT_COOLDOWN 0.25f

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
        return 1;
    }

    int score = 0;

    // Main game loop
    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        // Update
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
            .onVFX = Vfx_OnCollision,
            .vfxData = &vfx
        };
        Collision_Update(&collision);

        VfxPool_Update(&vfx, deltaTime);

        // Draw
        BeginDrawing();

            ClearBackground(BLUE);
            Renderer_DrawLevel(&renderer);
            EnemyPool_Draw(&enemies, &renderer);
            BulletPool_Draw(&bullets, &renderer);
            Player_Draw(&player, &renderer);
            VfxPool_Draw(&vfx, &renderer);
            Ui_Draw(&ui, &renderer, &player, score);

            DrawText(TextFormat("SCORE %d", score), 12, 12, 20, WHITE);
            DrawText(TextFormat("Energy %.f", player.energy), 12, 36, 20, WHITE);

        EndDrawing();
    }

    // De-Initialization
    VfxPool_Destroy(&vfx);
    EnemyPool_Destroy(&enemies);
    BulletPool_Destroy(&bullets);
    Renderer_Unload(&renderer);
    Ui_Unload(&ui);
    CloseWindow();        // Close window and OpenGL context

    return 0;
}