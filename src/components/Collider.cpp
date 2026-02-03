#include "Collider.h"

Collider::Collider() 
    : type(ColliderType::POINT),
      width(1),
      height(1),
      offsetX(0),
      offsetY(0),
      isSolid(true),
      isTrigger(false) {
}

Collider::Collider(ColliderType t, int w, int h)
    : type(t),
      width(w),
      height(h),
      offsetX(0),
      offsetY(0),
      isSolid(true),
      isTrigger(false) {
}

void Collider::setSize(int w, int h) {
    width = w;
    height = h;
}

void Collider::setOffset(int x, int y) {
    offsetX = x;
    offsetY = y;
}

bool Collider::checkCollision(int x1, int y1, int x2, int y2) const {
    // Colisión punto a punto (simple)
    return x1 == x2 && y1 == y2;
}

bool Collider::checkCollisionBox(int x1, int y1, int w1, int h1,
                                 int x2, int y2, int w2, int h2) const {
    // AABB (Axis-Aligned Bounding Box) collision
    return x1 < x2 + w2 &&
           x1 + w1 > x2 &&
           y1 < y2 + h2 &&
           y1 + h1 > y2;
}
