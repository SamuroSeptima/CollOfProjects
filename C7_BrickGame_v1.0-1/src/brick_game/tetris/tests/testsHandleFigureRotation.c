#include "tetris_tests.h"

START_TEST(handleTetFigureRotationNullGame) {
  int code = handleTetFigureRotation(NULL);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(handleTetFigureRotationValid) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};

  initializationTetrisGame(&game, &settings);
  spawnFigureLogicAndCalculateNext(&game);

  for (int i = 0; i < game.currentFigure.size; i++) {
    for (int j = 0; j < game.currentFigure.size; j++) {
      game.currentFigure.blocks[i][j].b = 1;
    }
  }

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < game.gameField.width; j++) {
      game.gameField.cells[i][j].b = 1;
    }
  }

  int code = handleTetFigureRotation(&game);

  ck_assert_int_eq(code, TEST_CHECK_CORRECT);

  int freeCode = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(freeCode, TEST_CHECK_CORRECT);
}
END_TEST

Suite *suiteHandleRotation() {
  Suite *suite = suite_create("suite handle rotation tetris Figure");

  TCase *caseTestsCorrect = tcase_create("Positive create tests");
  tcase_add_test(caseTestsCorrect, handleTetFigureRotationValid);
  suite_add_tcase(suite, caseTestsCorrect);

  TCase *caseTestsIncorrect = tcase_create("Negative create tests");
  tcase_add_test(caseTestsIncorrect, handleTetFigureRotationNullGame);
  suite_add_tcase(suite, caseTestsIncorrect);

  return suite;
}