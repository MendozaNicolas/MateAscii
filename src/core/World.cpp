#include "World.h"
#include <algorithm>

World::World(int w, int h) : width(w), height(h) {
  collisionSystem.setWorldBounds(width, height);
}

World::~World() {
  
}

void World::init() {
  entities.clear();
}

void World::spawnPlayer(int x, int y) {
  player = std::make_unique<Player>();
  player->spawn(x, y);
}

void World::addEntity(std::unique_ptr<Entity> entity) {
  entities.push_back(std::move(entity));
}

void World::update(float deltaTime) {
  if (player) {
    player->update(deltaTime);
  }

  for (auto& entity : entities) {
    if (entity->getIsAlive()) {
      entity->update(deltaTime);
    }
  }

  // Limpio entitades muertas
  removeDeadEntities();
}

void World::render(Canvas& canvas) {
  for (const auto& entity : entities) {
    if (entity->getIsAlive()) {
      canvas.drawChar(entity->getY(), entity->getX(), entity->getSprite());
    }
  }

  // Se dibuja el jugador ultimo para que quede arriba
  if (player && player->getIsAlive()) {
    canvas.drawChar(player->getY(), player->getX(), player->getSprite());
  }
}

bool World::movePlayer(int dx, int dy) {
  if (!player) return false;

  int newX = player->getX() + dx;
  int newY = player->getY() + dy;

  if (isPositionWalkable(newX, newY)) {
    player->setPosition(newX, newY);
    return true;
  }

  return false;
}

bool World::isPositionWalkable(int x, int y) {
  
  if (!collisionSystem.isInBounds(x, y)) {
    return false;
  }

  for (const auto& entity : entities) {
    if (entity->getIsAlive() && 
        entity->getCollider().getIsSolid() && 
        entity->collidesWithPoint(x, y)) {
      return false;
    }
  }

  return true;
}


Entity* World::getEntityAt(int x, int y) {
  for (auto& entity : entities) {
    if (entity->getIsAlive() && entity->collidesWithPoint(x, y)) {
      return entity.get();
    }
  }
  return nullptr;
}

void World::removeDeadEntities() {
  entities.erase(
    std::remove_if(entities.begin(), entities.end(),
      [](const std::unique_ptr<Entity>& entity) {
        return !entity->getIsAlive();
      }),
    entities.end()
  );
}
