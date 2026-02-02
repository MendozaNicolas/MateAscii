#include "Canvas.h"

Canvas::Canvas() : width(0), height(0), window(nullptr) {}

Canvas::~Canvas() {
  if (window && window != stdscr) {
    delwin(window);
  }
  endwin(); 
}

bool Canvas::init() {
  if (initscr() == NULL) {
        return false;
  }

  cbreak();
  noecho();
  curs_set(0);
  keypad(stdscr, TRUE);

  getmaxyx(stdscr, height, width);

  return true;
}

void Canvas::clear() {
  ::clear();
}

void Canvas::refresh() {
  ::refresh();
}

void Canvas::drawChar(int y, int x, char ch) {
  if (isInBounds(y, x)) {
    mvaddch(y, x, ch);
  }
}

void Canvas::drawString(int y, int x, const std::string& text) {
  if (isInBounds(y, x)) {
    mvprintw(y, x, "%s", text.c_str());
  }
}

void Canvas::drawString(int y, int x, const std::string& text, int colorPair) {
   if (isInBounds(y, x)) {
    setColor(colorPair);
    mvprintw(y, x, "%s", text.c_str());
    resetColor();
  }
}

void Canvas::drawBox(int y, int x, int h, int w) {
    // Esquinas
    drawChar(y, x, '+');
    drawChar(y, x + w - 1, '+');
    drawChar(y + h - 1, x, '+');
    drawChar(y + h - 1, x + w - 1, '+');
    
    // Líneas horizontales
    drawHorizontalLine(y, x + 1, w - 2);
    drawHorizontalLine(y + h - 1, x + 1, w - 2);
    
    // Líneas verticales
    drawVerticalLine(y + 1, x, h - 2);
    drawVerticalLine(y + 1, x + w - 1, h - 2);
}

void Canvas::drawHorizontalLine(int y, int x, int length, char ch) {
    for (int i = 0; i < length; i++) {
        drawChar(y, x + i, ch);
    }
}

void Canvas::drawVerticalLine(int y, int x, int length, char ch) {
    for (int i = 0; i < length; i++) {
        drawChar(y + i, x, ch);
    }
}

void Canvas::drawEntity(int y, int x, char sprite) {
  drawChar(y, x, sprite);
}

bool Canvas::isInBounds(int y, int x) const {
    return y >= 0 && y < height && x >= 0 && x < width;
}

void Canvas::enableColors() {
    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_WHITE, COLOR_BLACK);
        init_pair(2, COLOR_GREEN, COLOR_BLACK);
        init_pair(3, COLOR_RED, COLOR_BLACK);
        init_pair(4, COLOR_YELLOW, COLOR_BLACK);
        init_pair(5, COLOR_BLUE, COLOR_BLACK);
      colorsEnabled = true;
    } else {
      colorsEnabled = false;
  }
}

void Canvas::setColor(int colorPair) {
  if (colorsEnabled) {
    attron(COLOR_PAIR(colorPair));
  }
}

void Canvas::resetColor() {
    if (colorsEnabled) {
        attroff(COLOR_PAIR(1));
        attroff(COLOR_PAIR(2));
        attroff(COLOR_PAIR(3));
        attroff(COLOR_PAIR(4));
        attroff(COLOR_PAIR(5));
    }
}


