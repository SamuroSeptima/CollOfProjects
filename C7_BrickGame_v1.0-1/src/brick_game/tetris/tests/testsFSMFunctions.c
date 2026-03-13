#include "tetris_tests.h"

START_TEST(testPauseFinalState) {
  GameCurrentState game = {0};
  game.gameInfo.pause = false;

  pauseFinalState(&game);
  ck_assert_int_eq(game.signalState, PAUSE_FSM);
  ck_assert_int_eq(game.gameInfo.pause, true);

  pauseFinalState(&game);
  ck_assert_int_eq(game.signalState, MOVING_FSM);
  ck_assert_int_eq(game.gameInfo.pause, false);
}
END_TEST

START_TEST(testTerminateFinalState) {
  GameCurrentState game = {0};
  terminateFinalState(&game);
  ck_assert_int_eq(game.signalState, TERMINATE_FSM);
}
END_TEST

START_TEST(testLeftFinalState) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  spawnFigureLogicAndCalculateNext(&game);
  game.signalState = MOVING_FSM;
  game.currentFigure.x = 5;
  game.currentFigure.y = 5;

  for (int i = 0; i < game.currentFigure.size; i++) {
    for (int j = 0; j < game.currentFigure.size; j++) {
      game.currentFigure.blocks[i][j].b = 1;
    }
  }

  leftFinalState(&game);
  ck_assert_int_eq(game.currentFigure.x, 4);
  game.gameField.cells[game.currentFigure.y][game.currentFigure.x - 1].b = 1;

  leftFinalState(&game);
  ck_assert_int_eq(game.currentFigure.x, 4);
  ck_assert_int_eq(game.signalState, MOVING_FSM);
  freeMemoryTetrisGame(&game);
}
END_TEST

START_TEST(testRightFinalState) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  spawnFigureLogicAndCalculateNext(&game);
  game.signalState = MOVING_FSM;
  game.currentFigure.x = 3;
  game.currentFigure.y = 2;

  for (int i = 0; i < game.currentFigure.size; i++) {
    for (int j = 0; j < game.currentFigure.size; j++) {
      game.currentFigure.blocks[i][j].b = 1;
    }
  }

  rightFinalState(&game);
  ck_assert_int_eq(game.currentFigure.x, 4);

  game.gameField.cells[game.currentFigure.y][game.currentFigure.x + 1].b = 1;
  rightFinalState(&game);
  ck_assert_int_eq(game.currentFigure.x, 4);
  ck_assert_int_eq(game.signalState, MOVING_FSM);
  freeMemoryTetrisGame(&game);
}
END_TEST

START_TEST(testUpFinalState) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  spawnFigureLogicAndCalculateNext(&game);
  game.signalState = MOVING_FSM;

  upFinalState(&game);

  ck_assert_int_eq(game.signalState, MOVING_FSM);
  freeMemoryTetrisGame(&game);
}
END_TEST

START_TEST(testActionFinalState) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  spawnFigureLogicAndCalculateNext(&game);
  game.signalState = MOVING_FSM;

  actionFinalState(&game);
  ck_assert_int_eq(game.signalState, MOVING_FSM);
  freeMemoryTetrisGame(&game);
}
END_TEST

START_TEST(testDownFinalState) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  spawnFigureLogicAndCalculateNext(&game);
  game.signalState = MOVING_FSM;
  game.currentFigure.x = 3;
  game.currentFigure.y = 2;
  for (int i = 0; i < game.currentFigure.size; i++) {
    for (int j = 0; j < game.currentFigure.size; j++) {
      game.currentFigure.blocks[i][j].b = 1;
    }
  }

  downFinalState(&game);
  ck_assert_int_eq(game.currentFigure.y, 3);

  game.gameField.cells[game.currentFigure.y + 1][game.currentFigure.x].b = 1;
  downFinalState(&game);
  ck_assert_int_eq(game.currentFigure.y, 3);
  ck_assert_int_eq(game.signalState, MOVING_FSM);
  freeMemoryTetrisGame(&game);
}
END_TEST

START_TEST(testShiftFinalState) {
  GameCurrentState game = {0};
  game.currentFigure.x = 3;
  game.currentFigure.y = 3;
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  spawnFigureLogicAndCalculateNext(&game);
  game.signalState = MOVING_FSM;
  game.currentFigure.x = 3;
  game.currentFigure.y = 2;
  for (int i = 0; i < game.currentFigure.size; i++) {
    for (int j = 0; j < game.currentFigure.size; j++) {
      game.currentFigure.blocks[i][j].b = 1;
    }
  }
  game.gameField.cells[game.currentFigure.y + 1][game.currentFigure.x].b = 1;
  shiftFinalState(&game);
  ck_assert_int_eq(game.signalState, GAMEOVER_FSM);
  freeMemoryTetrisGame(&game);
}
END_TEST

START_TEST(testConnectFinalState) {
  GameCurrentState game = {0};
  game.signalState = SHIFTING_FSM;

  connectFinalState(&game);
  ck_assert_int_eq(game.signalState, MOVING_FSM);
}
END_TEST

START_TEST(testGameOverFinalState) {
  GameCurrentState game = {0};

  gameOverFinalState(&game);
  ck_assert_int_eq(game.signalState, GAMEOVER_FSM);
}
END_TEST

START_TEST(testStartFinalState) {
  GameCurrentState game = {0};

  startFinalState(&game);
  ck_assert_int_eq(game.signalState, MOVING_FSM);
}
END_TEST

Suite *suiteFinalStates() {
  Suite *suite = suite_create("suite final states");

  TCase *caseTestsCorrect = tcase_create("Final States Tests");
  tcase_add_test(caseTestsCorrect, testPauseFinalState);
  tcase_add_test(caseTestsCorrect, testTerminateFinalState);
  tcase_add_test(caseTestsCorrect, testLeftFinalState);
  tcase_add_test(caseTestsCorrect, testRightFinalState);
  tcase_add_test(caseTestsCorrect, testUpFinalState);
  tcase_add_test(caseTestsCorrect, testActionFinalState);
  tcase_add_test(caseTestsCorrect, testDownFinalState);
  tcase_add_test(caseTestsCorrect, testShiftFinalState);
  tcase_add_test(caseTestsCorrect, testConnectFinalState);
  tcase_add_test(caseTestsCorrect, testGameOverFinalState);
  tcase_add_test(caseTestsCorrect, testStartFinalState);

  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}
