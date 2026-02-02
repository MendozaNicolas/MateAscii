#ifndef SCENE_H
#define SCENE_H

#include "SceneType.h"

class Canvas;

class Scene {
protected: 
  // virtual void onEnter() = 0;
  // virtual void onExit() = 0;
  bool shouldChangeScene;
  SceneType nextSceneType;
  bool shouldQuit;

public:
  Scene();
  virtual ~Scene();

  int id;
  bool isActive;
  bool isPaused;
  SceneType type;

  virtual bool init() = 0;

  bool wantsSceneChange() const { return shouldChangeScene; }
  SceneType getNextScene() const { return nextSceneType; }
  bool wantsToQuit() const { return shouldQuit; }

  virtual void render(Canvas& canvas) = 0;
  virtual void update(float deltaTime) = 0;
  virtual void handleInput() = 0;
  virtual void cleanup() = 0;

  virtual void onEnter() = 0;
  virtual void onExit() = 0;

  void resetChangeFlags() {
        shouldChangeScene = false;
        shouldQuit = false;
  }
};
#endif
