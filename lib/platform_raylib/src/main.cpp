#include "raylib.h"

#include <cmath>

#include "platform/const.h"
#include "platform/entrypoint.h"

constexpr auto WINDOW_SCALE = 3;

RenderTexture2D target;

void UpdateDrawFrame() {
  BeginTextureMode(target);
  update_game();
  EndTextureMode();

  float scale = fmin((float)GetScreenWidth() / LCD_WIDTH, (float)GetScreenHeight() / LCD_HEIGHT);
  Rectangle targetTextureRect = { 0.0f, 0.0f, (float)LCD_WIDTH, (float)-LCD_HEIGHT };

  BeginDrawing();
  ClearBackground(BLACK);
  DrawTexturePro(target.texture, targetTextureRect,
                 { (GetScreenWidth() - ((float)LCD_WIDTH * scale)) * 0.5f, (GetScreenHeight() - ((float)LCD_HEIGHT * scale)) * 0.5f,
                   (float)LCD_WIDTH * scale, (float)LCD_HEIGHT * scale },
                 { 0.0f, 0.0f }, 0.0f, WHITE);
  EndDrawing();
}

int main(int argc, char const *argv[]) {
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);

  init_game();

  InitWindow(LCD_WIDTH * WINDOW_SCALE, LCD_HEIGHT * WINDOW_SCALE, game_name());

  target = LoadRenderTexture(LCD_WIDTH, LCD_HEIGHT);
  SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);

  SetTargetFPS(TARGET_FPS);

  while (!WindowShouldClose())  // Detect window close button or ESC key
  {
    UpdateDrawFrame();
  }

  CloseWindow();

  return 0;
}
