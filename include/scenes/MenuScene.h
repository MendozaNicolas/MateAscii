#ifndef MENUSCENE_H
#define MENUSCENE_H

#include "Scene.h"
#include "Canvas.h"
#include <string>
#include <vector>

class MenuScene : public Scene {
private:
  std::vector<std::string> menuOptions =  {"Play", "Options -WIP-", "Quit"};
  int selectedOption;
  bool userConfirm;
  bool blinkState;
  float blinkTimer;

  std::vector<std::string> title = {
    "__  __       _            _             _ _", 
    "|  \\/  | __ _| |_ ___     / \\   ___  ___(_|_)",
    "| |\\/| |/ _` | __/ _ \\   / _ \\ / __|/ __| | |",
    "| |  | | (_| | || ___/  / ___ \\\\__ \\ (__| | |",
    "|_|  |_|\\__,_|\\__\\___| /_/   \\_\\___/\\___|_|_|",
  };

  void handleSelection();

public:
  MenuScene();
  ~MenuScene();
  bool init();
  void update(float deltaTime);
  void render(Canvas& canvas);
  void handleInput(); 
  void cleanup();

  void onEnter();
  void onExit();
};
#endif
