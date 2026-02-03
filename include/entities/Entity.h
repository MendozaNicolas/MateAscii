#ifndef ENTITY_H
#define ENTITY_H

#include <string>
#include "Collider.h"

class Entity {
protected:
  float health;
  float damage;
  int speed;

  int posX;
  int posY;

  char sprite;
  bool isAlive;

  Collider collider;

  void die();
public:
  Entity();
  virtual ~Entity();

  int id;
  std::string name;

  virtual void spawn(int x, int y);
  void setPosition(int x, int y);
  int getX() const { return posX; }
  int getY() const { return posY; }

  void heal(float amount);
  void hurt(float amount);
  float getHealth() const;
  void setHealth(float h);
  
  float getDamage() const;
  void setDamage(float damage);

  
  bool getIsAlive() const { return isAlive; }

  virtual char getSprite() const { return sprite; }
  virtual void render();
  virtual void update(float deltaTime);

  Collider& getCollider() { return collider; }
  const Collider& getCollider() const { return collider; }
  bool collidesWith(const Entity& other) const;
  bool collidesWithPoint(int x, int y) const;

};

#endif
