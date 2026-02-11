#ifndef COLLIDER_H
#define COLLIDER_H

enum class ColliderType {
  POINT,
  BOX,
  CIRCLE
};

class Collider {
private:
  ColliderType type;

  int width;
  int height;
  int offsetX;
  int offsetY;

  bool isSolid;
  bool isTrigger;
public:
  Collider();
  Collider(ColliderType type, int w = 1, int h = 1);

  ColliderType getType() const { return type; }
  int getWidth() const { return width; }
  int getHeight() const { return height; }
  int getOffsetX() const { return offsetX; }
  int getOffsetY() const { return offsetY; }
  bool getIsSolid() const { return isSolid; }
  bool getIsTrigger() const { return isTrigger; }

  void setSize(int w, int h);
  void setOffset(int x, int y);
  void setIsSolid(bool solid) {  isSolid = solid; }
  void setIsTrigger(bool trigger) { isTrigger = trigger; }

  bool checkCollision(int x1, int y1, int x2, int y2) const;
  bool checkCollisionBox(int x1, int y1, int w1, int h1,
                         int x2, int y2, int w2, int h2) const;
};
#endif
