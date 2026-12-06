#include "raylib.h"
#include "renderer.h"

#define BASE_SCREEN_WIDTH 640
#define BASE_SCREEN_HEIGHT 480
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

    // Main game loop
    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        // Update
        Renderer_UpdateLevel(&renderer, deltaTime);
        // Draw
        BeginDrawing();

            ClearBackground(BLUE);
            Renderer_DrawLevel(&renderer);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    Renderer_Unload(&renderer);
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}