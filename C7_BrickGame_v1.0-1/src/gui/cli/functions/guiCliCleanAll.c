#include "../include/gui_cli.h"

void cleanupGui(GameWindows *windows) {
  refresh();
  destroyWindow(windows->mainWindow);
  destroyWindow(windows->gameWindow);
  destroyWindow(windows->nextWindow);
  destroyWindow(windows->infoWindow);
  destroyWindow(windows->lvlWindow);
  destroyWindow(windows->speedWindow);
  destroyWindow(windows->scoreWindow);
  destroyWindow(windows->highScoreWindow);
  destroyWindow(windows->helpWindow);

  endwin();
}