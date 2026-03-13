#include "../include/gui_cli.h"

void createWindow(WINDOW **win, int height, int width, int starty, int startx) {
  *win = newwin(height, width, starty, startx);
  box(*win, 0, 0);
  wrefresh(*win);
}

void destroyWindow(WINDOW *window) {
  if (window != NULL) {
    werase(window);
    wrefresh(window);
    delwin(window);
  }
}

void updateInfoWindow(WINDOW *win, const char *label, int value,
                      int color_pair) {
  werase(win);
  box(win, 0, 0);
  wattron(win, COLOR_PAIR(color_pair));
  mvwprintw(win, 1, 1, "%s: %d", label, value);
  wattroff(win, COLOR_PAIR(color_pair));
  wrefresh(win);
}