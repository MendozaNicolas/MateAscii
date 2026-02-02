#ifndef GAME_H
#define GAME_H

#include <iostream>
#include "Canvas.h"
#include "SceneManager.h"
#include <chrono> // Esto se usa para la implementacion de Delta Time.

class Game {
private:
  Canvas canvas;
  SceneManager sceneManager;
  bool isRunning;

  std::chrono::time_point<std::chrono::high_resolution_clock> lastFrameTime;
  
  float calculateDeltaTime();
  void signalHandler(int signum);

public:
  Game();
  ~Game();
  
  bool init();
  void run();
};

#endif
