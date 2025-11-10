#include "raylib.h"

int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Soft Light + Bloom (Fixed)");

    // 1st pass: scene without lighting
    RenderTexture2D scene = LoadRenderTexture(screenWidth, screenHeight);

    // 2nd pass: scene with lighting applied
    RenderTexture2D litScene = LoadRenderTexture(screenWidth, screenHeight);

    Shader lightShader = LoadShader(0, "light.fs");
    Shader bloomShader = LoadShader(0, "bloom.fs");

    int uLightPos = GetShaderLocation(lightShader, "lightPos");
    int uLightRadius = GetShaderLocation(lightShader, "lightRadius");
	int uAspect = GetShaderLocation(lightShader, "aspect");

    float lightRadius = 0.35f;  // normalized radius
	float aspect = (float)screenWidth / (float)screenHeight;

    SetTargetFPS(60);

	Texture2D texture = LoadTexture("assets/asteroid4.png");
    while (!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();
        Vector2 lightPosNorm = { mouse.x / screenWidth, 1.0f - mouse.y / screenHeight };

        // -----------------
        // Pass 1: Draw raw scene
        // -----------------
        BeginTextureMode(scene);
		ClearBackground(BLACK);
		// DrawRectangle(100, 150, 200, 150, RED);
		// DrawCircle(500, 250, 60, YELLOW);
		int textureScale = 2;
		DrawTexturePro(texture, 
				(Rectangle){ 0, 0, texture.width, texture.height },
				(Rectangle){ 
				screenWidth/2 - texture.width * textureScale/2,
				screenHeight/2 - texture.height * textureScale/2,
				texture.width*textureScale, 
				texture.height*textureScale},
				(Vector2){ 0, 0 }, 0.0f, WHITE);

        EndTextureMode();

        // -----------------
        // Pass 2: Apply lighting
        // -----------------
		BeginTextureMode(litScene);
		ClearBackground(BLACK);

		BeginShaderMode(lightShader);
		SetShaderValue(lightShader, uAspect, &aspect, SHADER_UNIFORM_FLOAT);
		SetShaderValue(lightShader, uLightPos, &lightPosNorm, SHADER_UNIFORM_VEC2);
		SetShaderValue(lightShader, uLightRadius, &lightRadius, SHADER_UNIFORM_FLOAT);

		DrawTextureRec(scene.texture,
				(Rectangle){ 0, 0, (float)scene.texture.width, (float)-scene.texture.height },
				(Vector2){ 0, 0 },
				WHITE);
		EndShaderMode();

		EndTextureMode();

        // -----------------
        // Pass 3: Bloom
        // -----------------
		BeginDrawing();
		ClearBackground(BLACK);

		BeginShaderMode(bloomShader);
		DrawTextureRec(litScene.texture,
				(Rectangle){ 0, 0, (float)litScene.texture.width, (float)-litScene.texture.height },
				(Vector2){ 0, 0 },
				WHITE);
		EndShaderMode();

		DrawFPS(10, 10);
        EndDrawing();
    }

    UnloadRenderTexture(scene);
    UnloadRenderTexture(litScene);
    UnloadShader(lightShader);
    UnloadShader(bloomShader);

    CloseWindow();
    return 0;
}

