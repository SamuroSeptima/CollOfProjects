#include "../include/gui_cli.h"

void printUiTetrisGame(GameInfo_t game, GameWindows *windows,
                       FinalStateMachine action, bool *switchAction) {
  if (action != START_FSM && action != GAMEOVER_FSM) {
    if (game.field != NULL) {
      printField(game, windows->gameWindow);
    }

    if (game.next != NULL) {
      printNextFigure(game, windows->nextWindow, false);
    }
    *switchAction = true;
  } else if (action == GAMEOVER_FSM && *switchAction) {
    printField(game, windows->gameWindow);
    printNextFigure(game, windows->nextWindow, true);
    printGreetingGameWindow(windows->gameWindow);
    printGreetingNextWindow(windows->nextWindow);
    *switchAction = false;
  }

  printInfo(game, windows);

  printHelp(windows->helpWindow, game.pause);
  refresh();
}

void GuiRefreshSymbolBufferAfterCreateNewFigure() { flushinp(); }
