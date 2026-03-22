#include "raylib.h"
#include "raymath.h"

struct Window {
  Window(int width, int height, const char* title) {
    InitWindow(width, height, title);
  };

  ~Window() { CloseWindow(); }
};

int main() {
  Window(1000, 1000, "C++ Particle Simulator");

	while (!WindowShouldClose()) {

	};

  return 0;
}
