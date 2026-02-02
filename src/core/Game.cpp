#include "Game.h"

static bool ncursesActive = false;

Game::Game() : isRunning(false) {}

Game::~Game() {
  if (ncursesActive) {
        endwin();
        ncursesActive = false;
  }
}

void Game::signalHandler(int signum) {
    // Solo llamar endwin() si ncurses está activo
    if (ncursesActive) {
        endwin();
        ncursesActive = false;
    }
    
    std::cout << "\nProgram interrupted (signal: " << signum << ")" << std::endl;
    exit(signum);
}

bool Game::init() {
  if (!canvas.init()) {
    return false;
  }
 
  ncursesActive = true;

  canvas.enableColors();
  
  sceneManager.init(canvas);

  lastFrameTime = std::chrono::high_resolution_clock::now(); 
  // player = std::make_unique<Player>();
  // int centerX = canvas.getWidth() / 2;
  // int centerY = canvas.getHeight() / 2;
  // player->spawn(centerX, centerY);

  return true;
}

void Game::run() {
  isRunning = true;

  while (isRunning) {
   float deltaTime = calculateDeltaTime(); 

    sceneManager.handleInput();
    sceneManager.update(deltaTime);
    sceneManager.render();

    if (sceneManager.shouldQuit()) {
      isRunning = false;
    }

    napms(16); // ~60 FPS (1000ms/60 ≈ 16ms)
  }
}

// void Game::handleInput() {
//   nodelay(stdscr, TRUE);
//   int ch = getch();
//
//   switch(ch) {
//     case 'q':
//     case 'Q':
//       isRunning = false;
//       break;
//     case KEY_UP:
//     case 'w':
//     case 'W':
//       player->moveUp();
//      break;
//     case 's':
//     case 'S':
//       player->moveDown();
//       break;
//     case 'a':
//     case 'A':
//       player->moveLeft();
//       break;
//     case 'd':
//     case 'D':
//       player->moveRight();
//       break;
//   }
// }

float Game::calculateDeltaTime() {
  auto currentFrameTime = std::chrono::high_resolution_clock::now();
  std::chrono::duration<float> elapsed = currentFrameTime - lastFrameTime;
  lastFrameTime = currentFrameTime;

  return elapsed.count();
}

// void Game::update() {
//   // todo logica del juego (fisica, colisiones, etc)
//   int x = player->getX();
//   int y = player->getY();
//
//   if (x < 1) player->setPosition(1, y);
//   if (x >= canvas.getWidth() - 1) player->setPosition(canvas.getWidth() - 2, y);
//   if (y < 1) player->setPosition(x, 1);
//   if (y >= canvas.getHeight() - 1) player->setPosition(x, canvas.getHeight() - 2);
//
// }
//
// void Game::render() {
//   canvas.clear();
//
//   // Dibuja el marco
//   canvas.drawBox(0, 0, canvas.getHeight(), canvas.getWidth());
//
//   // Título
//   canvas.drawString(0, 2, " Mate ASCII ");
//
//   if (player && player->getIsAlive()) {
//     canvas.drawEntity(player->getY(), player->getX(), player->getSprite());
//   }
//
//
//   // HUD - Info del jugador
//   std::string healthStr = "HP: " + std::to_string((int)player->getHealth());
//   std::string levelStr = "Lvl: " + std::to_string(player->getLevel());
//
//   canvas.drawString(canvas.getHeight() - 1, 2, healthStr);
//   canvas.drawString(canvas.getHeight() - 1, 12, levelStr);
//
//   // Instrucciones
//   canvas.drawString(canvas.getHeight() - 1, canvas.getWidth() - 22, "WASD/Arrows - Q:Quit");
//
//   canvas.refresh();
// }
