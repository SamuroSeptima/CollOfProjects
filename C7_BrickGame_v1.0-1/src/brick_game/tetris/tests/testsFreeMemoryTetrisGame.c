#include "tetris_tests.h"

START_TEST(freeMemoryGameNull) {
  GameCurrentState *game = NULL;

  int code = freeMemoryTetrisGame(game);

  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(freeMemoryGameCorrect) {
  GameCurrentState game = {0};
  game.currentFigure.size = TETRIS_SIZE_FIGURE;
  game.gameField.height = 10;
  game.allFigurest.count = COUNT_TYPE_FIGURES;

  game.currentFigure.blocks =
      (Block **)allocate2DArray(game.currentFigure.size, sizeof(Block *));
  game.gameField.cells =
      (Block **)allocate2DArray(game.gameField.height, sizeof(Block *));
  game.allFigurest.blocks =
      (Block **)allocate2DArray(game.allFigurest.count, sizeof(Block *));

  ck_assert_ptr_nonnull(game.currentFigure.blocks);
  ck_assert_ptr_nonnull(game.gameField.cells);
  ck_assert_ptr_nonnull(game.allFigurest.blocks);

  int code = freeMemoryTetrisGame(&game);

  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
  ck_assert_ptr_null(game.currentFigure.blocks);
  ck_assert_ptr_null(game.gameField.cells);
  ck_assert_ptr_null(game.allFigurest.blocks);
}
END_TEST

Suite *suiteFreeMemoryTetrisGame() {
  Suite *suite = suite_create("suite free memory tetris game");

  TCase *caseTestsFalse = tcase_create("False free memory tests");
  tcase_add_test(caseTestsFalse, freeMemoryGameNull);
  suite_add_tcase(suite, caseTestsFalse);

  TCase *caseTestsCorrect = tcase_create("Correct free memory tests");
  tcase_add_test(caseTestsCorrect, freeMemoryGameCorrect);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}
