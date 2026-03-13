#include "tetris_tests.h"

START_TEST(eraseGameFieldLinesGameNull) {
  int count = eraseGameFieldLines(NULL);
  ck_assert_int_eq(count, 0);
}
END_TEST

START_TEST(eraseGameFieldLinesEmptyField) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);

  int count = eraseGameFieldLines(&game);
  ck_assert_int_eq(count, 0);

  int code = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
}
END_TEST

START_TEST(eraseGameFieldLinesFilledField) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < game.gameField.width; j++) {
      game.gameField.cells[i][j].b = 1;
    }
  }

  int count = eraseGameFieldLines(&game);
  ck_assert_int_eq(count, 2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < game.gameField.width; j++) {
      ck_assert_int_eq(game.gameField.cells[i][j].b, 0);
    }
  }

  int code = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
}
END_TEST

Suite *suiteEraseGameFieldLines() {
  Suite *suite = suite_create("suite erase game field lines");

  TCase *caseTestsIncorrect = tcase_create("Negative erase tests");
  tcase_add_test(caseTestsIncorrect, eraseGameFieldLinesGameNull);
  suite_add_tcase(suite, caseTestsIncorrect);

  TCase *caseTestsCorrect = tcase_create("Positive erase tests");
  tcase_add_test(caseTestsCorrect, eraseGameFieldLinesEmptyField);
  tcase_add_test(caseTestsCorrect, eraseGameFieldLinesFilledField);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}