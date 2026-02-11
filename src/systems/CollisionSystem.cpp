#include "CollisionSystem.h"
#include "Entity.h"

CollisionSystem::CollisionSystem()
  : worldWidth(0), worldHeight(0) {
}

void CollisionSystem::setWorldBounds(int width, int height) {
  worldWidth = width;
  worldHeight = height;
}

bool CollisionSystem::isInBounds(int x, int y) const {
  return x >= 1 && x < worldWidth - 1 &&
         y >= 1 && y < worldHeight - 1;
}

bool CollisionSystem::checkPointCollision(int x, int y, const Entity* entity) const {
  if (!entity) return false;
  return entity->collidesWithPoint(x, y);
}

bool CollisionSystem::checkEntityCollision(const Entity* a, const Entity* b) const {
  if (!a || !b) return false;
  return a->collidesWith(*b);
}

void CollisionSystem::getCollisions(const Entity* entity,
                                    const std::vector<Entity*>& others,
                                    std::vector<Entity*>& outCollisions) const {
  outCollisions.clear();

  for (Entity* other : others) {
    if (other != entity && checkEntityCollision(entity, other)) {
      outCollisions.push_back(other);
    }
  }
}

void CollisionSystem::clampToBounds(int& x, int& y) const {
  if (x < 1) x = 1;
  if (x >= worldWidth - 1) x = worldWidth - 2;
  if (y < 1) y = 1;
  if (y >= worldHeight - 1) y = worldHeight - 2;
}

void CollisionSystem::resolveCollision (Entity* a, Entity* b) {
  // Esto es más complejo - depende de cómo se quiere resolver
  // Por ahora, simplemente empujar a 'a' fuera de 'b'
    
  int dx = a->getX() - b->getX();
  int dy = a->getY() - b->getY();
    
  // Empujar en la dirección de mayor separación
  if (abs(dx) > abs(dy)) {
      // Empujar horizontalmente
      if (dx > 0) {
          a->setPosition(b->getX() + b->getCollider().getWidth(), a->getY());
      } else {
          a->setPosition(b->getX() - a->getCollider().getWidth(), a->getY());
      }
  } else {
      // Empujar verticalmente
      if (dy > 0) {
          a->setPosition(a->getX(), b->getY() + b->getCollider().getHeight());
      } else {
          a->setPosition(a->getX(), b->getY() - a->getCollider().getHeight());
      }
  }
}
