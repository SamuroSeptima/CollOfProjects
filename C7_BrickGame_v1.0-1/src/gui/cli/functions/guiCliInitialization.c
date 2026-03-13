#include "../include/gui_cli.h"

void initializationTetrisGameGuiCli(GameWindows *windows) {
  initializationNcursesSettings();
  initializationNcursesColors();
  initializationNcursesWindows(windows);

  printTetrisGameWindow(windows->mainWindow);
  printGreetingGameWindow(windows->gameWindow);
  printGreetingNextWindow(windows->nextWindow);
  refresh();
}

void initializationNcursesSettings() {
  initscr();
  curs_set(0);
  start_color();
  cbreak();
  noecho();
  nodelay(stdscr, TRUE);
  scrollok(stdscr, TRUE);
}

void initializationNcursesColors() {
  init_pair(1, COLOR_BLACK, COLOR_BLACK);
  init_pair(2, COLOR_GREEN, COLOR_GREEN);
  init_pair(3, COLOR_CYAN, COLOR_CYAN);
  init_pair(4, COLOR_MAGENTA, COLOR_MAGENTA);
  init_pair(5, COLOR_RED, COLOR_RED);
  init_pair(6, COLOR_BLUE, COLOR_BLUE);
  init_pair(7, COLOR_YELLOW, COLOR_YELLOW);
  init_pair(8, COLOR_WHITE, COLOR_WHITE);
  init_pair(9, COLOR_WHITE, COLOR_BLACK);
  init_pair(10, COLOR_YELLOW, COLOR_BLACK);
  init_pair(11, COLOR_GREEN, COLOR_BLACK);
  refresh();
}

void initializationNcursesWindows(GameWindows *windows) {
  createWindow(&windows->mainWindow, 25, 65, 0, 0);
  createWindow(&windows->gameWindow, 22, 22, 2, 1);
  createWindow(&windows->nextWindow, 9, 12, 2, 24);
  createWindow(&windows->lvlWindow, 3, 40, 12, 24);
  createWindow(&windows->speedWindow, 3, 40, 15, 24);
  createWindow(&windows->scoreWindow, 3, 40, 18, 24);
  createWindow(&windows->highScoreWindow, 3, 40, 21, 24);
  createWindow(&windows->helpWindow, 9, 27, 2, 37);
  refresh();
}
