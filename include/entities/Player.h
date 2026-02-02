#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"

class Player : public Entity {
private:
  int experience;
  int level;

public:
  Player();
  ~Player();

  void spawn(int x, int y) override;
  char getSprite() const override;

  void moveUp();
  void moveDown();
  void moveLeft();
  void moveRight();

  void addExperience(int exp);
  int getLevel() const { return level; }
};

#endif
