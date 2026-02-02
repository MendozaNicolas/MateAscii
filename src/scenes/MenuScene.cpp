#include "MenuScene.h"

MenuScene::MenuScene() {
  // menuOptions = {"Play", "Options", "Quit"};
}

MenuScene::~MenuScene() {}

bool MenuScene::init() {
  type = SceneType::MENU;

  selectedOption = 0;
    
  userConfirm = false;
  shouldChangeScene = false;
  shouldQuit = false;
    
    
  isActive = true;
  isPaused = false;
    
  // (A implementar) Cargar título ASCII art
  // title = loadAsciiArt("assets/title.txt");

  return true;
}

void MenuScene::handleInput() {
  nodelay(stdscr, TRUE);
  int ch = getch();

  switch(ch) { 
    case KEY_UP:
    case 'w':
    case 'W':
      selectedOption--;
      if (selectedOption < 0) {
        selectedOption = menuOptions.size() - 1;  // Wrap around
      }
      break;
    case KEY_DOWN:
    case 's':
    case 'S':
      selectedOption++;
      if (selectedOption >= (int)menuOptions.size()) {
        selectedOption = 0;  // Wrap around
      }
      break;
    case 'e':
    case 'E':
    case 10:
    case KEY_ENTER:
      userConfirm = true;
      break;
  }

}

void MenuScene::handleSelection() {
    // Procesar según la opción seleccionada
    switch(selectedOption) {
        case 0:  // Play
            shouldChangeScene = true;
            nextSceneType = SceneType::GAME;
            break;
            
        case 2:  // Quit
            shouldQuit = true;
            break;
            
        default:
            break;
    }
}

void MenuScene::update(float deltaTime) {
  if (userConfirm) {
    // Verificar que opcion el usuario eligió y cambiar a dicha escena 
    handleSelection();
    userConfirm = false;
  }

  blinkTimer += deltaTime;
  if (blinkTimer >= 0.5f) {  // Cada 0.5 segundos
      blinkState = !blinkState;
      blinkTimer = 0.0f;
  }
}

void MenuScene::render(Canvas& canvas) {
  canvas.clear();

  int canvasWidth = canvas.getWidth();
  int canvasHeight = canvas.getHeight();
  
  // Dibuja el marco
  canvas.drawBox(0, 0, canvas.getHeight(), canvas.getWidth());
  
  int titleStartY = 3;

  for (size_t i = 0; i < title.size(); i++) {
    int titleX = (canvasWidth - title[i].length()) / 2;
    int titleY = titleStartY;
    titleStartY++;

    canvas.drawString(titleY, titleX, title[i]);
  }

  for (size_t i = 0; i < menuOptions.size(); i++) {
    titleStartY += 2;
    int optionX = (canvasWidth - menuOptions[i].length()) / 2;
    int optionY = titleStartY;
  
    // int colorPair;
    // if (i == selectedOption) {
    //   colorPair = blinkState ? 4 : 1;
    // } else {
    //   colorPair = 1;
    // }
    int colorPair = (i == selectedOption) ? 4 : 1;

    if (i == selectedOption) {
      canvas.drawString(optionY, optionX - 3, ">", colorPair);
    }

    canvas.drawString(optionY, optionX, menuOptions[i], colorPair);
  }

  // Título
  // canvas.drawString(0, 2, " Mate ASCII ");
  
  // if (player && player->getIsAlive()) {
  //   canvas.drawEntity(player->getY(), player->getX(), player->getSprite());
  // }
  //

  // HUD - Info del jugador
  // std::string healthStr = "HP: " + std::to_string((int)player->getHealth());
  // std::string levelStr = "Lvl: " + std::to_string(player->getLevel());
  //
  // canvas.drawString(canvas.getHeight() - 1, 2, healthStr);
  // canvas.drawString(canvas.getHeight() - 1, 12, levelStr);

  // Instrucciones
  canvas.drawString(canvasHeight - 2, 2, "Use arrows to navigate, ENTER to select");
    
  canvas.refresh();

}

void MenuScene::cleanup() {
  // todo
}

void MenuScene::onEnter() {
    // Resetear estado al entrar
    selectedOption = 0;
    userConfirm = false;
    shouldChangeScene = false;
    shouldQuit = false;
}

void MenuScene::onExit() {
    // Nada por ahora
}

