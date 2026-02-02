#include <iostream>
#include "Game.h"
#include <ncurses.h>


using namespace std;

int main (int argc, char *argv[]) {
  Game game;

  if(!game.init()){
    return -1;
  }
  
  game.run();
 
  endwin();

  return 0;
}
