#include "tetris_tests.h"

START_TEST(gameWasNotInitialize) {
  GameCurrentState *game = NULL;

  int code = initializationGameField(game);

  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(gameHasIncorrectFieldData) {
  GameCurrentState game = {0};
  game.gameField.height = 0;
  game.gameField.width = -10;

  int code = initializationGameField(&game);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(gameCorrectInitializeFields) {
  GameCurrentState game = {0};
  game.gameField.height = 10;
  game.gameField.width = 10;

  int code = initializationGameField(&game);

  ck_assert_int_eq(code, TEST_CHECK_CORRECT);

  freeMemoryTetrisGame(&game);
}
END_TEST

Suite *suiteInitializationTetrisField() {
  Suite *suite = suite_create("suite initialization tetris fields");

  TCase *caseTestsFalse = tcase_create("False initialization tests");
  tcase_add_test(caseTestsFalse, gameWasNotInitialize);
  tcase_add_test(caseTestsFalse, gameHasIncorrectFieldData);
  suite_add_tcase(suite, caseTestsFalse);

  TCase *caseTestsCorrect = tcase_create("Correct initialization tests");
  tcase_add_test(caseTestsCorrect, gameCorrectInitializeFields);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}