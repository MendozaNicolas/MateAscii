#ifndef GAME_H
#define GAME_H

#include "Canvas.h"
#include "Player.h"
#include <memory>

class Game {
private:
  Canvas canvas;
  bool isRunning;

  std::unique_ptr<Player> player;
  
  void handleInput();
  void update();
  void render();

public:
  Game();
  ~Game();
  
  bool init();
  void run();
};

#endif
