#include "raylib.h"

#include <cmath>

namespace {
constexpr int screenWidth = 800;
constexpr int screenHeight = 450;
constexpr float gravity = 9.82f;
constexpr float restitution = 0.8f;
constexpr float stopVelocity = 20.0f;

struct Ball {
  float x;
  float y;
  float radius;
  Color color;
  float velocityY;
};

void updateBall(Ball &ball, float dt) {
  ball.velocityY += gravity * dt;
  ball.y += ball.velocityY * dt;

  if (ball.y + ball.radius > screenHeight) {
    ball.y = screenHeight - ball.radius;
    ball.velocityY = -restitution * ball.velocityY;

    if (std::fabs(ball.velocityY) < stopVelocity) {
      ball.velocityY = 0.0f;
    }
  }
}
} // namespace

int main() {
  InitWindow(screenWidth, screenHeight, "physics - bouncing ball");
  SetTargetFPS(60);

  Ball ball{
      static_cast<float>(screenWidth) / 2.0f,
      static_cast<float>(screenHeight) / 2.0f,
      50.0f,
      MAROON,
      10.0f,
  };

  while (!WindowShouldClose()) {
    updateBall(ball, GetFrameTime());

    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawCircle(static_cast<int>(ball.x), static_cast<int>(ball.y), ball.radius,
               ball.color);
    DrawText(TextFormat("Y-pos: %.2f", ball.y), 10, 10, 20, DARKGRAY);
    DrawText(TextFormat("Velocity: %.2f m/s", ball.velocityY), 10, 35, 20,
             DARKGRAY);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
