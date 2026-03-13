#include "include/game.h"

void tetrisInitializationSettings(InitSettings *settings,
                                  GameCurrentState *game,
                                  GameWindows *windows) {
  srand(time(NULL));
  setlocale(LC_ALL, "");

  *settings = (InitSettings){.fieldWidth = TETRIS_WIDTH_FIELD,
                             .fieldHeight = TETRIS_HEIGHT_FIELD,
                             .figureSize = TETRIS_SIZE_FIGURE,
                             .dir = PATH_TO_FIGURES_DIR,
                             .format = FORMAT_FILE_FIGURES,
                             .count = COUNT_TYPE_FIGURES};
  *game = (GameCurrentState){0};
  *windows = (GameWindows){0};
}

void tetrisInitializationGame(InitSettings *settings, GameCurrentState *game,
                              GameWindows *windows,
                              action ***finalStateMachineMatrix) {
  initializationTetrisGame(game, settings);
  *finalStateMachineMatrix = createFinalStateMachineMatrix();
  initializationTetrisGameGuiCli(windows);
}

void tetrisMainGameLoop(GameCurrentState *game, GameWindows *windows,
                        action ***finalStateMachineMatrix) {
  struct timespec sp_start, sp_end, ts1, ts2 = {0, 0};
  bool switchStates = true;
  UserAction_t action = None;
  while (game->signalState != TERMINATE_FSM) {
    clock_gettime(CLOCK_MONOTONIC, &sp_start);
    if (game->ticksLeft <= 0 && game->signalState != PAUSE_FSM &&
        game->signalState != START_FSM) {
      game->ticksLeft = game->ticksToDown;
      shiftFinalState(game);
      if (game->stateAction) {
        GuiRefreshSymbolBufferAfterCreateNewFigure();
        game->stateAction = false;
      }
    }

    action = getPlayerAction();

    if (action != None) {
      userInput(game, action, *finalStateMachineMatrix, false);
    }
    GameInfo_t gameInfo = updateCurrentState(game);
    printUiTetrisGame(gameInfo, windows, game->signalState, &switchStates);
    clock_gettime(CLOCK_MONOTONIC, &sp_end);
    if (!(game->signalState == START_FSM ||
          game->signalState == GAMEOVER_FSM)) {
      if (sp_end.tv_sec - sp_start.tv_sec <= 0 &&
          (ts2.tv_nsec = (BASIC_DELAY_NANO_FORMAT -
                          game->gameInfo.speed * BASIC_DECREMENT_DELAY) -
                         (sp_end.tv_nsec - sp_start.tv_nsec)) > 0) {
        nanosleep(&ts2, &ts1);
      }
    }
  }
}

void tetrisCleanupGame(GameCurrentState *game, GameWindows *windows,
                       action ***finalStateMachineMatrix) {
  freeMemoryTetrisGame(game);
  cleanupGui(windows);
  freeFinalStateMachineMatrix(finalStateMachineMatrix);
}

int main() {
  InitSettings settings = {0};
  GameCurrentState game = {0};
  GameWindows windows = {0};
  action **finalStateMachineMatrix = NULL;
  tetrisInitializationSettings(&settings, &game, &windows);
  tetrisInitializationGame(&settings, &game, &windows,
                           &finalStateMachineMatrix);
  tetrisMainGameLoop(&game, &windows, &finalStateMachineMatrix);
  tetrisCleanupGame(&game, &windows, &finalStateMachineMatrix);

  return 0;
}
