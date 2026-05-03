#include "raylib.h"
#include <time.h>
#include <vector>

const int screen_width = 800;
const int screen_height = 450;
const int ball_radius = 20;

int ball_x = screen_width / 2;
int ball_y = screen_height / 2;

bool isGameOver = false;

int pipe_width = 70;
int pipe_height = 450;

int score = 0;

class Ball {
public:
  int speed_x = 60;
  int speed_y = -2;
  Sound jump_sound = LoadSound("assets/audio/sfx/jump_sound.wav");

  void Draw() { DrawCircle(ball_x, ball_y, ball_radius, GREEN); }

  void Update() {
    if (ball_y < 0 || ball_y > screen_height) {
      isGameOver = true;
    }

    if (IsKeyPressed(KEY_SPACE)) {
      PlaySound(jump_sound);
      ball_y -= speed_x;
    } else {
      ball_y -= speed_y;
    }
  }
};

class Pipe {
public:
  Sound score_sound = LoadSound("assets/audio/sfx/score_sound.wav");

  int pSpeed = 2;
  int xPos;
  int yPos = 0;
  int gapY;
  int gap_height = 135;

  int bottom_start;
  int bottom_end;

  Pipe() {
    xPos = screen_width;
    gapY = GetRandomValue(50, 280);

    bottom_start = gapY + gap_height;
    bottom_end = screen_height - bottom_start;
  }

  void Draw() {
    // top pipe
    DrawRectangle(xPos, 0, pipe_width, gapY, GRAY);
    // bottom pipe
    DrawRectangle(xPos, bottom_start, pipe_width, bottom_end, GRAY);
  }

  void Update() {
    if (ball_x == xPos + pipe_width) {
      score++;
      PlaySound(score_sound);
    }

    Vector2 ball_center = {(float)ball_x, (float)ball_y};

    Rectangle top_bound = {(float)xPos, 0, (float)pipe_width, (float)gapY};
    if (CheckCollisionCircleRec(ball_center, ball_radius, top_bound)) {
      isGameOver = true;
    }

    Rectangle bottom_bound = {(float)xPos, (float)bottom_start,
                              (float)pipe_width, (float)bottom_end};
    if (CheckCollisionCircleRec(ball_center, ball_radius, bottom_bound)) {
      isGameOver = true;
    }
    xPos -= pSpeed;
  }
};

enum Option { PLAY, QUIT };
void MainMenu() {
  int rectWidth = 120;
  int rectHeight = 60;
  float rectX = (800 / 2.0f) - (rectWidth / 2.0f);
  float rectY = (450 / 2.0f) - (rectHeight / 2.0f);
  Color play_color = GOLD;
  Color quit_color = WHITE;
  Option selected = PLAY;
  while (!WindowShouldClose()) {
    // updates
    if (IsKeyPressed(KEY_ENTER) && selected == PLAY) {
      break;
    }
    if (IsKeyPressed(KEY_ENTER) && selected == QUIT) {
      CloseAudioDevice();
      CloseWindow();
    }

    if (IsKeyPressed(KEY_UP) && selected == QUIT) {
      selected = PLAY;
      play_color = GOLD;
      quit_color = WHITE;
    }
    if (IsKeyPressed(KEY_DOWN) && selected == PLAY) {
      selected = QUIT;
      quit_color = GOLD;
      play_color = WHITE;
    }

    // drawings
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawRectangle(rectX, rectY, rectWidth, rectHeight, BLACK);
    DrawText("PLAY", rectX + 8, rectY + 8, 40, play_color);

    DrawRectangle(rectX, rectY + (rectHeight + 2), rectWidth, rectHeight,
                  BLACK);
    DrawText("QUIT", rectX + 8, rectY + (rectHeight + 8), 40, quit_color);

    EndDrawing();
  }
}
int main() {

  SetRandomSeed(time(NULL));

  InitWindow(screen_width, screen_height, "FlappyBall");
  InitAudioDevice();

  Ball ball;
  std::vector<Pipe> pipes;

  Sound game_over = LoadSound("assets/audio/sfx/game_over.wav");

  SetTargetFPS(60);

  MainMenu();

  pipes.push_back(Pipe());

  while (!WindowShouldClose() && !(isGameOver)) {
    // Updates
    ball.Update();
    // Spawn pipes
    if (pipes.back().xPos < (screen_width - 300)) {
      pipes.push_back(Pipe());
    }
    // Delete pipes
    if (pipes.front().xPos < -pipe_width) {
      pipes.erase(pipes.begin());
    }

    // Drawings
    BeginDrawing();
    ClearBackground(RAYWHITE);

    for (int i = 0; i < pipes.size(); i++) {
      pipes[i].Update();
      pipes[i].Draw();
    }
    DrawText(TextFormat("%d", score), 2, 0, 100, BLACK);
    ball.Draw();

    EndDrawing();
  }
  PlaySound(game_over);
  // GameOver Screen
  while (!IsKeyPressed(KEY_ENTER) && !WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    const char *message = "GAME OVER!";
    int font_size = 75;
    int text_width = MeasureText(message, font_size);
    DrawText(message, (screen_width / 2) - (text_width / 2),
             (screen_height / 2) - (font_size / 2), font_size, BLACK);
    DrawText(TextFormat("Score: %d", score),
             (screen_width / 2) - (text_width / 2),
             (screen_height / 2) + (font_size / 2), font_size - 25, BLACK);
    EndDrawing();
  }

  CloseAudioDevice();
  CloseWindow();

  return 0;
}
