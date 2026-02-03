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

bool Entity::collidesWith(const Entity& other) const {
    if (collider.getType() == ColliderType::POINT && 
        other.collider.getType() == ColliderType::POINT) {
        // Colisión punto a punto
        return collider.checkCollision(posX, posY, other.posX, other.posY);
    }
    
    if (collider.getType() == ColliderType::BOX && 
        other.collider.getType() == ColliderType::BOX) {
        // Colisión caja a caja
        return collider.checkCollisionBox(
            posX + collider.getOffsetX(), 
            posY + collider.getOffsetY(),
            collider.getWidth(),
            collider.getHeight(),
            other.posX + other.collider.getOffsetX(),
            other.posY + other.collider.getOffsetY(),
            other.collider.getWidth(),
            other.collider.getHeight()
        );
    }
    
    // Colisión mixta (punto vs caja)
    // Implementar luego
    
    return false;
}

bool Entity::collidesWithPoint(int x, int y) const {
    if (collider.getType() == ColliderType::POINT) {
        return posX == x && posY == y;
    }
    
    if (collider.getType() == ColliderType::BOX) {
        int x1 = posX + collider.getOffsetX();
        int y1 = posY + collider.getOffsetY();
        int x2 = x1 + collider.getWidth();
        int y2 = y1 + collider.getHeight();
        
        return x >= x1 && x < x2 && y >= y1 && y < y2;
    }
    
    return false;
}
