#include "GameScene.h"
#include "Canvas.h"

GameScene::GameScene() {}

GameScene::~GameScene() {}

bool GameScene::init() {
  type = SceneType::GAME;
  isActive = true; 
  isPaused = false;

  shouldChangeScene = false;

  world = std::make_unique<World>(80, 24);
  world->init();
  world->spawnPlayer(10, 10);
 

  return true;
}

void GameScene::update(float deltaTime) {
  if (!world) return;

  world->update(deltaTime);

  // int x = player->getX();
  // int y = player->getY();
  //
  // if (x < 1) player->setPosition(1, y);
  // if (x >= canvas.getWidth() - 1) player->setPosition(canvas.getWidth() - 2, y);
  // if (y < 1) player->setPosition(x, 1);
  // if (y >= canvas.getHeight() - 1) player->setPosition(x, canvas.getHeight() - 2);
  //
}

void GameScene::render(Canvas& canvas) {
  int currentWidth = canvas.getWidth();
  int currentHeight = canvas.getHeight();
    
  // if (lastCanvasWidth == 0 || lastCanvasHeight == 0) {
  //     lastCanvasWidth = currentWidth;
  //     lastCanvasHeight = currentHeight;
  //
  //     // Ajustar tamaño del mundo
  //     world = std::make_unique<World>(currentWidth, currentHeight);
  //     world->init();
  //     world->spawnPlayer(currentWidth / 2, currentHeight / 2);
  // }

  canvas.clear();

  // Dibuja el marco
  canvas.drawBox(0, 0, canvas.getHeight(), canvas.getWidth());
  // Título
  canvas.drawString(0, 2, " Mate ASCII ");

  world->render(canvas);

  if (world->getPlayer()) {
    std::string healthStr = "HP: " + std::to_string((int)world->getPlayer()->getHealth());
    canvas.drawString(canvas.getHeight() - 1, 2, healthStr);

    std::string posStr = "Pos: " + std::to_string(world->getPlayer()->getX()) + 
                        "," + std::to_string(world->getPlayer()->getY());
    canvas.drawString(canvas.getHeight() - 1, 15, posStr);  
  }
 
  canvas.refresh();
}

void GameScene::handleInput() {
  timeout(0);
  int ch;
  while ((ch = getch()) != ERR) {
    if (ch == 27) { // 27 = ESC
      shouldChangeScene = true;
      nextSceneType = SceneType::MENU;
    }
    handlePlayerMovement(ch); 
  }
}

void GameScene::handlePlayerMovement(int ch) {
  int dx = 0, dy = 0;
    
  switch(ch) {
      case KEY_UP:
      case 'w':
      case 'W':
          dy = -1;
          break;
      case KEY_DOWN:
      case 's':
      case 'S':
          dy = 1;
          break;
      case KEY_LEFT:
      case 'a':
      case 'A':
          dx = -1;
          break;
      case KEY_RIGHT:
      case 'd':
      case 'D':
          dx = 1;
          break;
      default:
          return;  // No hay movimiento
    }
    
  // El World maneja la colisión automáticamente
  if (world->movePlayer(dx, dy)) {
      // Movimiento exitoso
  } else {
      // Movimiento bloqueado por colisión
      // Aquí podrías reproducir sonido de "bonk" o similar
  }
}

void GameScene::cleanup() {
  world.reset();
}

void GameScene::onEnter() {
  shouldChangeScene = false;
  shouldQuit = false;
}

void GameScene::onExit() {

}
