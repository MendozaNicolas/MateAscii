#ifndef WORLD_H
#define WORLD_H

#include <vector>
#include <memory>
#include "Player.h"
#include "Entity.h"
#include "Canvas.h"
#include "CollisionSystem.h"


class World {
private:
  std::unique_ptr<Player> player;
  std::vector<std::unique_ptr<Entity>> entities;
  
  CollisionSystem collisionSystem;

  int width;
  int height;

  // Para despues: TileMaps

public:
  World(int w, int h);
  ~World();

  void init();
  void spawnPlayer(int x, int y);
  void addEntity(std::unique_ptr<Entity> entity);

  void update(float deltaTime);
  void render(Canvas& canvas);

  bool movePlayer(int dx, int dy);  // dx, dy = delta (ej: -1, 0 para izquierda)
  void movePlayerTo(int x, int y);  // Movimiento absoluto
    
  Player* getPlayer() { return player.get(); }
  const Player* getPlayer() const { return player.get(); }
    
  int getWidth() const { return width; }
  int getHeight() const { return height; }
    
  const std::vector<std::unique_ptr<Entity>>& getEntities() const { 
    return entities; 
  }
    
  CollisionSystem& getCollisionSystem() { return collisionSystem; }
    
  Entity* getEntityAt(int x, int y);
  bool isPositionWalkable(int x, int y);
    
  void removeDeadEntities();
};
#endif
