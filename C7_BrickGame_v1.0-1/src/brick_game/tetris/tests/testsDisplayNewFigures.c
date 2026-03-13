#include "tetris_tests.h"

START_TEST(updateNextFigureDisplayGameNull) {
  int code = updateNextFigureDisplay(NULL);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(updateNextFigureDisplayCorrect) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  spawnFigureLogicAndCalculateNext(&game);

  int code = updateNextFigureDisplay(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);

  ck_assert_ptr_nonnull(game.gameInfo.next);
  for (int i = 0; i < game.allFigurest.size; i++) {
    ck_assert_ptr_nonnull(game.gameInfo.next[i]);
    for (int j = 0; j < game.allFigurest.size; j++) {
      ck_assert_int_ge(game.gameInfo.next[i][j], 0);
    }
  }

  code = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
}
END_TEST

START_TEST(updateNextFigureDisplayWithExistingNextFigure) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  spawnFigureLogicAndCalculateNext(&game);

  game.gameInfo.next = (int **)allocate2DArray(
      game.allFigurest.size, sizeof(int) * game.allFigurest.size);
  for (int i = 0; i < game.allFigurest.size; i++) {
    for (int j = 0; j < game.allFigurest.size; j++) {
      game.gameInfo.next[i][j] = 0;
    }
  }

  int code = updateNextFigureDisplay(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);

  ck_assert_ptr_nonnull(game.gameInfo.next);
  for (int i = 0; i < game.allFigurest.size; i++) {
    ck_assert_ptr_nonnull(game.gameInfo.next[i]);
    for (int j = 0; j < game.allFigurest.size; j++) {
      ck_assert_int_ge(game.gameInfo.next[i][j], 0);
    }
  }

  code = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
}
END_TEST

Suite *suiteUpdateNextFigureDisplay() {
  Suite *suite = suite_create("suite update next figure display");

  TCase *caseTestsIncorrect = tcase_create("Negative update tests");
  tcase_add_test(caseTestsIncorrect, updateNextFigureDisplayGameNull);
  suite_add_tcase(suite, caseTestsIncorrect);

  TCase *caseTestsCorrect = tcase_create("Positive update tests");
  tcase_add_test(caseTestsCorrect, updateNextFigureDisplayCorrect);
  tcase_add_test(caseTestsCorrect,
                 updateNextFigureDisplayWithExistingNextFigure);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}