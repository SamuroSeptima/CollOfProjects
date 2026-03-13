#include "tetris_tests.h"

START_TEST(freeMemoryGameInfoNull) {
  GameCurrentState *game = NULL;

  int code = freeMemoryCLIGameInfo(game);

  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(freeMemoryGameInfoCorrect) {
  GameCurrentState game = {0};
  game.gameInfo.next = (int **)allocate2DArray(5, sizeof(int *));
  game.gameInfo.field = (int **)allocate2DArray(10, sizeof(int *));
  game.allFigurest.size = 5;
  game.gameField.height = 10;

  ck_assert_ptr_nonnull(game.gameInfo.next);
  ck_assert_ptr_nonnull(game.gameInfo.field);

  int code = freeMemoryCLIGameInfo(&game);

  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
  ck_assert_ptr_null(game.gameInfo.next);
  ck_assert_ptr_null(game.gameInfo.field);
}
END_TEST

Suite *suiteFreeMemoryCLIGameInfo() {
  Suite *suite = suite_create("suite free memory CLI game info");

  TCase *caseTestsFalse = tcase_create("False free memory tests");
  tcase_add_test(caseTestsFalse, freeMemoryGameInfoNull);
  suite_add_tcase(suite, caseTestsFalse);

  TCase *caseTestsCorrect = tcase_create("Correct free memory tests");
  tcase_add_test(caseTestsCorrect, freeMemoryGameInfoCorrect);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}
