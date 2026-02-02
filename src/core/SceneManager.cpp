#include "SceneManager.h"
#include "Scene.h"
#include "MenuScene.h"
#include "GameScene.h"

SceneManager::SceneManager() 
  : currentScene(nullptr), 
    canvas(nullptr),
    quitRequested(false) {
}

SceneManager::~SceneManager() {
  if (currentScene) {
        currentScene->cleanup();
        delete currentScene;
  }
}

void SceneManager::init(Canvas& canvasRef) {
  canvas = &canvasRef;

  currentScene = new MenuScene();
  if (currentScene) {
    currentScene->init();
    currentScene->onEnter();
  }
}

void SceneManager::handleInput() {
  if (currentScene && currentScene->isActive) {
    currentScene->handleInput();
  }
}

void SceneManager::render() {
  if (currentScene && canvas) {
    currentScene->render(*canvas);
  }
}

void SceneManager::update(float deltaTime) {
  if (currentScene && currentScene->isActive) {
    currentScene->update(deltaTime);
    
    checkSceneChange();
  }
}

void SceneManager::checkSceneChange() {
    if (!currentScene) return;
    
    // Verificar si quiere salir del juego
    if (currentScene->wantsToQuit()) {
        quitRequested = true;
        return;
    }
    
    // Verificar si quiere cambiar de escena
    if (currentScene->wantsSceneChange()) {
        SceneType nextScene = currentScene->getNextScene();
        changeScene(nextScene);
    }
}

void SceneManager::changeScene(SceneType newType) {
    // Salir de la escena actual
    if (currentScene) {
        currentScene->onExit();
        currentScene->cleanup();
        delete currentScene;
        currentScene = nullptr;
    }
    
    // Crear nueva escena
    switch (newType) {
        case SceneType::MENU:
            currentScene = new MenuScene();
            break;
            
        case SceneType::GAME:
            currentScene = new GameScene();
            break;
            
        case SceneType::PAUSE:
            // currentScene = new PauseScene();
            break;
            
        case SceneType::GAME_OVER:
            // currentScene = new GameOverScene();
            break;
            
        default:
            // Fallback a menú
            currentScene = new MenuScene();
            break;
    }
    
    // Inicializar nueva escena
    if (currentScene) {
        currentScene->init();
        currentScene->onEnter();
    }
}


