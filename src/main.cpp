#include "raylib.h"

#include <cmath>
#include <numbers>

namespace {

// Screen size
constexpr int screenWidth = 800;  // pixels
constexpr int screenHeight = 450; // pixels

constexpr float pixelPerMeter = 100.0f;
constexpr float worldWidth = screenWidth / pixelPerMeter;   // 8 meter
constexpr float worldHeight = screenHeight / pixelPerMeter; // 4.5 meter

// Math constants
constexpr float pi = std::numbers::pi_v<float>;

// Space related constants
constexpr float gravity = 9.82f; // m/s^2
constexpr float surfaceFriction = 0.8f;
constexpr float airFriction = 0.001f;

// Ball constants
constexpr float restitution = 0.7f;
constexpr float stopVelocity = 0.2f; // m/s

constexpr float launchSpeed = 10.0;  // m/s
constexpr float launchAngle = 70.0f; // degrees

float angleRadian = launchAngle * pi / 180.0f;

struct Ball {

  // Position
  float posX; // meter
  float posY; // meter

  // Kinematics
  float velocityX; // m/s
  float velocityY; // m/s

  // Characteristics
  float radius; // meter
  Color color;
};

void updateBall(Ball &ball, float dt) {
  // Check if the ball if on the floor
  const bool restingOnFloor =
      ball.posY + ball.radius >= worldHeight && ball.velocityY == 0.000001f;

  // Update velocity
  if (!restingOnFloor) {
    ball.velocityY += gravity * dt;
  }

  // Air resistant
  ball.velocityX -= ball.velocityX * airFriction * dt;
  ball.velocityY -= ball.velocityY * airFriction * dt;

  // Update position
  ball.posY += ball.velocityY * dt;
  ball.posX += ball.velocityX * dt;

  // Floor
  if (ball.posY + ball.radius > worldHeight) {
    ball.posY = worldHeight - ball.radius;
    if (ball.velocityY > stopVelocity) {
      ball.velocityY = -restitution * ball.velocityY;
    } else {
      ball.velocityY = 0.0f;
    }
    ball.velocityX *= surfaceFriction; // loses horizontal speed
  }
  // Ceiling
  if (ball.posY - ball.radius < 0.0f) {
    ball.posY = ball.radius;
    if (ball.velocityY < 0.0f) {
      ball.velocityY = -restitution * ball.velocityY;
    }
    ball.velocityX *= surfaceFriction; // same
  }

  // Right wall
  if (ball.posX + ball.radius > worldWidth) {
    ball.posX = worldWidth - ball.radius;
    ball.velocityX = -restitution * ball.velocityX;
  }
  // Left wall
  if (ball.posX - ball.radius < 0.0f) {
    ball.posX = ball.radius;
    ball.velocityX = -restitution * ball.velocityX;
  }
  if (std::abs(ball.velocityX) < stopVelocity)
    ball.velocityX = 0;
}
float meterToPixelX(float x) { return x * pixelPerMeter; }
float meterToPixelY(float y) { return y * pixelPerMeter; }

} // namespace

int main() {
  InitWindow(screenWidth, screenHeight, "physics - bouncing ball");
  SetTargetFPS(60);

  Ball ball{
      .posX = 0.10f,
      .posY = 0.10f,
      .velocityX = launchSpeed * std::cos(angleRadian),
      .velocityY = -launchSpeed * std::sin(angleRadian),
      .radius = 0.10f, // 10 cm
      .color = MAROON,
  };

  while (!WindowShouldClose()) {
    updateBall(ball, GetFrameTime());

    BeginDrawing();
    ClearBackground(RAYWHITE);

    DrawCircle(static_cast<int>(meterToPixelX(ball.posX)),
               static_cast<int>(meterToPixelY(ball.posY)),
               ball.radius * pixelPerMeter, ball.color);

    DrawText(TextFormat("x = %.2f m", ball.posX), 10, 10, 20, DARKGRAY);
    DrawText(TextFormat("y = %.2f m", ball.posY), 10, 35, 20, DARKGRAY);
    DrawText(TextFormat("vx = %.2f m/s", ball.velocityX), 10, 60, 20, DARKGRAY);
    DrawText(TextFormat("vy = %.2f m/s", ball.velocityY), 10, 85, 20, DARKGRAY);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
