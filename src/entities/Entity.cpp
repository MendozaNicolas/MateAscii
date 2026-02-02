#include "Entity.h"

Entity::Entity()
  : health(100.0f),
    damage(10.0f),
    speed(1),
    posX(0),
    posY(0),
    sprite('?'),
    isAlive(false),
    id(0),
    name("Entity") {
}

Entity::~Entity() {
  // todo
}

void Entity::spawn(int x, int y) {
  posX = x;
  posY = y;
  isAlive = true;
}

void Entity::setPosition(int x, int y) {
  posX = x;
  posY = y;
}

void Entity::heal(float amount) {
  health += amount;
  if (health > 100.0f) {
    health = 100.0f;
  }  
}

void Entity::hurt(float amount) {
  health -= amount;
  if (health <= 0) {
    die();
  }
}

float Entity::getHealth() const {
  return health;
}

void Entity::setHealth(float h) {
  health = h;
}

float Entity::getDamage() const {
  return damage;
}

void Entity::setDamage(float d) {
  damage = d;
}

void Entity::die() {
  isAlive = false;
}

void Entity::render() {

}

void Entity::update(float deltaTime) {

}
