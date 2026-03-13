#ifndef CLI_H
#define CLI_H
#include <ncurses.h>

#include "../../../brick_game/tetris/include/tetris_objects.h"
#include "../../../general/include/general.h"

#define KEY_LEFT_ASCII 68
#define KEY_RIGHT_ASCII 67
#define KEY_DOWN_ASCII 66
#define KEY_UP_ASCII 65
#define KEY_ENTER_ASCII 10
#define KEY_SPACE_ASCII 32
#define KEY_QUIT_ASCII 113
#define KEY_PAUSE_ASCII 112

#define GUI_WIDTH_FIELD 10
#define GUI_HEIGHT_FIELD 20

#define NEXT_FIGURE_SIZE 5

typedef struct {
  WINDOW *mainWindow;
  WINDOW *gameWindow;
  WINDOW *nextWindow;
  WINDOW *infoWindow;
  WINDOW *lvlWindow;
  WINDOW *speedWindow;
  WINDOW *scoreWindow;
  WINDOW *highScoreWindow;
  WINDOW *helpWindow;
} GameWindows;

UserAction_t getPlayerAction();

void initializationTetrisGameGuiCli(GameWindows *windows);
void initializationNcursesSettings();
void initializationNcursesColors();
void initializationNcursesWindows(GameWindows *windows);

void printCenteredText(WINDOW *window, int start_row, const char *text);

void printTetrisGameWindow(WINDOW *mainWindow);
void printGreetingGameWindow(WINDOW *gameWindow);
void printGreetingNextWindow(WINDOW *nextWindow);

void printField(GameInfo_t game, WINDOW *gameWindow);
void printNextFigure(GameInfo_t game, WINDOW *nextWindow, bool clearField);
void printInfo(GameInfo_t game, GameWindows *windows);

void printUiTetrisGame(GameInfo_t game, GameWindows *windows,
                       FinalStateMachine action, bool *switchAction);
void GuiRefreshSymbolBufferAfterCreateNewFigure();

void createWindow(WINDOW **window, int height, int width, int starty,
                  int startx);
void destroyWindow(WINDOW *window);

void updateInfoWindow(WINDOW *win, const char *label, int value,
                      int color_pair);

void printHelp(WINDOW *helpWindow, bool pause);
void cleanupGui(GameWindows *windows);

#endif