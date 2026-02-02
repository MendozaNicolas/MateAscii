#ifndef CANVAS_H
#define CANVAS_H

#include <ncurses.h>
#include <string>

class Canvas {
private:
  int width;
  int height;
  WINDOW* window;
  bool colorsEnabled;

public:
  Canvas();
  ~Canvas();

  bool init();
  void clear();
  void refresh();
  
  // Metodos de dibujo
  void drawChar(int y, int x, char ch);
  void drawString(int y, int x, const std::string& text);
  void drawString(int y, int x, const std::string& text, int colorPair);
  void drawBox(int y, int x, int height, int width);
  void drawHorizontalLine(int y, int x, int length, char ch = '-');
  void drawVerticalLine(int y, int x, int length, char ch = '|');

  // Metodos de dibujo en mapa
  void drawEntity(int y, int x, char sprite);

    
  // Utilidades
  int getWidth() const { return width; }
  int getHeight() const { return height; }
  bool isInBounds(int y, int x) const;
    
  // Colores (opcional)
  void enableColors();
  void setColor(int colorPair);
  void resetColor();
};

#endif
