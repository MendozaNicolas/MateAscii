#include "Scene.h"

Scene::Scene() 
    : id(0), 
      isActive(false), 
      isPaused(false), 
      type(SceneType::NONE),
      shouldChangeScene(false),
      nextSceneType(SceneType::NONE),
      shouldQuit(false) {
}

Scene::~Scene() {}


