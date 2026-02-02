#ifndef GAMESCENE_H
#define GAMESCENE_H

#include "Scene.h"
#include "Canvas.h"
#include "Player.h"
#include <memory>

class GameScene : public Scene {
private:
  std::unique_ptr<Player> player;

  void cleanup();

public:
  GameScene();
  ~GameScene();
  bool init();
  void update(float deltaTime);
  void render(Canvas& canvas);
  void handleInput();

  void onEnter();
  void onExit();
};
#endif
