#include "../include/gui_cli.h"

void printTetrisGameWindow(WINDOW *mainWindow) {
  wattron(mainWindow, COLOR_PAIR(10));
  printCenteredText(mainWindow, 1, "TETRIS");
  wattroff(mainWindow, COLOR_PAIR(10));
}

void printGreetingGameWindow(WINDOW *gameWindow) {
  wattron(gameWindow, COLOR_PAIR(10));
  printCenteredText(gameWindow, 10, "PRESS ENTER");
  printCenteredText(gameWindow, 12, "TO START");
  wattroff(gameWindow, COLOR_PAIR(10));
}

void printGreetingNextWindow(WINDOW *nextWindow) {
  wattron(nextWindow, COLOR_PAIR(10));
  printCenteredText(nextWindow, 3, "NEXT");
  printCenteredText(nextWindow, 5, "FIGURE");
  wattroff(nextWindow, COLOR_PAIR(10));
}

void printField(GameInfo_t game, WINDOW *gameWindow) {
  for (int i = 0; i < GUI_HEIGHT_FIELD; i++) {
    for (int j = 0; j < GUI_WIDTH_FIELD; j++) {
      int sym = game.field[i][j];
      wattron(gameWindow, COLOR_PAIR(sym));
      mvwaddch(gameWindow, i + 1, j * 2 + 1, ' ');
      mvwaddch(gameWindow, i + 1, j * 2 + 2, ' ');
      wattroff(gameWindow, COLOR_PAIR(sym));
    }
  }
  wrefresh(gameWindow);
}

void printNextFigure(GameInfo_t game, WINDOW *nextWindow, bool clearField) {
  int starty = (8 - NEXT_FIGURE_SIZE) / 2;
  for (int i = 0; i < NEXT_FIGURE_SIZE; i++) {
    for (int j = 0; j < NEXT_FIGURE_SIZE; j++) {
      int sym = clearField ? 0 : game.next[i][j] != 0 ? game.next[i][j] : 1;
      wattron(nextWindow, COLOR_PAIR(sym));
      mvwaddch(nextWindow, starty + i + 1, j * 2 + 1, ' ');
      mvwaddch(nextWindow, starty + i + 1, j * 2 + 2, ' ');
      wattroff(nextWindow, COLOR_PAIR(sym));
    }
  }
  wrefresh(nextWindow);
}

void printHelp(WINDOW *helpWindow, bool pause) {
  werase(helpWindow);
  box(helpWindow, 0, 0);
  wattron(helpWindow, COLOR_PAIR(9));
  if (pause) {
    printCenteredText(helpWindow, 4, "PAUSE");
  } else {
    mvwprintw(helpWindow, 1, 1, "KEY CONTROL");
    mvwprintw(helpWindow, 3, 1, "PAUSE: P");
    mvwprintw(helpWindow, 4, 1, "QUIT: Q");
    mvwprintw(helpWindow, 5, 1, "MOVING: KLEFT KRIGHT");
    mvwprintw(helpWindow, 6, 1, "ROTATING: SPACE");
    mvwprintw(helpWindow, 7, 1, "SPEED UP: KDOWN");
  }
  wattroff(helpWindow, COLOR_PAIR(9));
  wrefresh(helpWindow);
}

void printInfo(GameInfo_t game, GameWindows *windows) {
  updateInfoWindow(windows->lvlWindow, "Lvl", game.level, 11);
  updateInfoWindow(windows->speedWindow, "Speed", game.speed, 11);
  updateInfoWindow(windows->scoreWindow, "Score", game.score, 11);
  updateInfoWindow(windows->highScoreWindow, "High score", game.high_score, 11);
}

void printCenteredText(WINDOW *window, int start_row, const char *text) {
  int width = getmaxx(window);
  int len = strlen(text);
  int start_col = (width - len) / 2;
  mvwprintw(window, start_row, start_col, "%s", text);
  wrefresh(window);
}
