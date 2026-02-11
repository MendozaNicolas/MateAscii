#ifndef COLLISIONSYSTEM_H
#define COLLISIONSYSTEM_H

#include <vector>

class Entity;

class CollisionSystem {
private: 
  int worldWidth;
  int worldHeight;

public:
  CollisionSystem();

  void setWorldBounds(int width, int height);

  bool isInBounds(int x, int y) const;

  bool checkPointCollision(int x, int y, const Entity* entity) const;
  
  bool checkEntityCollision(const Entity* a, const Entity* b) const;

  void getCollisions(const Entity* entity,
    const std::vector<Entity*>& others,
    std::vector<Entity*>& outCollisions) const;

  void clampToBounds(int& x, int& y) const;

  void resolveCollision(Entity* a, Entity* b);
};

#endif
