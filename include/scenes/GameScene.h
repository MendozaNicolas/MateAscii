#ifndef GAMESCENE_H
#define GAMESCENE_H

#include "Scene.h"
#include "World.h"
#include <memory>

class GameScene : public Scene {
private:
  std::unique_ptr<World> world;

  int lastCanvasWidth;
  int lastCanvasHeight;

  void handlePlayerMovement(int ch);


public:
  GameScene();
  ~GameScene();

  bool init() override;
  void update(float deltaTime) override;
  void render(Canvas& canvas) override;
  void handleInput() override;
  void cleanup() override; 
  void onEnter() override;
  void onExit() override;
};
#endif
