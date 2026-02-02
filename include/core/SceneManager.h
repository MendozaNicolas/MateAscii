#ifndef SCENEMANAGER_H
#define SCENEMANAGER_H

#include "Canvas.h"
#include "Scene.h"
#include "SceneManager.h"

class SceneManager {
private:
  Canvas* canvas;
  Scene* currentScene;

  bool quitRequested;

  void checkSceneChange();
  
public:
  SceneManager();
  ~SceneManager();

  void init(Canvas& canvasRef);
  void update(float deltaTime);
  void render();
  void handleInput();
  void changeScene(SceneType type);

  bool shouldQuit() const { return quitRequested; }
};
#endif
