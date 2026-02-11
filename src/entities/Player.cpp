#include <Player.h>

Player::Player() : Entity() {
  name = "Player";
  sprite = '@';
  health = 100.0f;
  damage = 15.0f;
  speed = 1;
  experience = 0;
  level = 1;

  collider.setIsSolid(true);
  collider.setIsTrigger(false);
}

Player::~Player() {

}

void Player::spawn(int x, int y) {
  Entity::spawn(x, y);
}

char Player::getSprite() const {
  return sprite;
}

void Player::moveUp() {
  if (isAlive) {
    posY--;
  }
}

void Player::moveDown() {
  if (isAlive) {
    posY++;
  }
}

void Player::moveLeft() {
  if (isAlive) {
    posX--;
  }
}

void Player::moveRight() {
  if (isAlive) {
    posX++;
  }
}

void Player::addExperience(int exp) {
  experience += exp;
  if (experience >= level * 100) {
    level++;
    experience = 0;
  }
}
