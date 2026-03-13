#include "tetris_tests.h"

START_TEST(initSettingsWasNullReference) {
  InitSettings *settings = NULL;
  GameCurrentState game = {0};
  int code = initializationTetrisGame(&game, settings);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(initSettingsCorrect) {
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  GameCurrentState game = {0};
  int code = initializationTetrisGame(&game, &settings);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);

  ck_assert_int_eq(game.gameField.height, TETRIS_HEIGHT_FIELD);
  ck_assert_int_eq(game.gameField.width, TETRIS_WIDTH_FIELD);
  ck_assert_int_eq(game.allFigurest.size, TETRIS_SIZE_FIGURE);
  ck_assert_int_eq(game.allFigurest.count, COUNT_TYPE_FIGURES);

  freeMemoryTetrisGame(&game);
}
END_TEST

Suite *suiteInitializationTetrisGame() {
  Suite *suite = suite_create("suite initialization tetris game");

  TCase *caseTestsFalse = tcase_create("False initialization tests");
  tcase_add_test(caseTestsFalse, initSettingsWasNullReference);
  suite_add_tcase(suite, caseTestsFalse);

  TCase *caseTestsCorrect = tcase_create("Correct initialization tests");
  tcase_add_test(caseTestsCorrect, initSettingsCorrect);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}