#ifndef TETRIS_TEST_H
#define TETRIS_TEST_H

#include <check.h>

#include "../include/tetris.h"

void runSuiteTest(Suite *test);
void runAllSuiteTests();

Suite *suiteInitializationTetrisGame();
Suite *suiteInitializationTetrisField();
Suite *suiteInitializationGameSettings();
Suite *suiteFillFieldsEmptySymbols();
Suite *suiteInitializationAllFiguresFromDir();
Suite *suiteWritingFigureToArray();
Suite *suiteInitializationFiguresFromFile();

Suite *suiteInitializationTetrisFigure();
Suite *suiteInitializationSpawnFigures();
Suite *suiteUpdateNextFigureDisplay();

Suite *suiteFreeMemoryTetrisGame();
Suite *suiteFreeMemoryCLIGameInfo();
Suite *suiteAllocate2DArray();
Suite *suiteFree2DArray();

Suite *suiteLoadDataScore();
Suite *suiteSaveHighScore();

Suite *suiteEraseGameFieldLines();
Suite *suiteCountScoreTetrisGame();
Suite *suiteCollisionTetrisFigures();

Suite *suiteFinalStateMachine();
Suite *suiteFinalStates();

Suite *suiteUpdateCurrentState();

Suite *suitePlantFigureOnField();

Suite *suiteUpdateTetrisField();

Suite *suiteUserInput();

Suite *suiteHandleRotation();
Suite *suiteRotationTetFigure();

#define TEST_CHECK_CORRECT 0
#define TEST_CHECK_INCORRECT 1
#define TEST_OTHER_ERROR -1

#define SAVE_TEMP_DATA "brick_game/tetris/tests/temp_files/temp_data.txt"
#define CORRECT_FIGURE "figures/i_shape.tetris"

#define UNCORRECT_FIGURE \
  "brick_game/tetris/tests/incorrect_files/uncorrect_figure.tetris"

#define UNCORRECT_SCORE \
  "brick_game/tetris/tests/incorrect_files/uncorrect_score.data"

#define UNCORRECT_SCORE_NEGATIVE \
  "brick_game/tetris/tests/incorrect_files/uncorrect_score_negative.data"

#define CORRECT_SCORE "brick_game/tetris/tests/correct_files/correct_score.data"

#define CORRECT_SCORE_FOR_SAVE \
  "brick_game/tetris/tests/correct_files/correct.data"

#endif
