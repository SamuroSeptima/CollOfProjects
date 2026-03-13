#include "tetris_tests.h"

START_TEST(updateCurrentStateNullGame) {
  GameInfo_t defaultState = {0};

  GameInfo_t result = updateCurrentState(NULL);

  ck_assert_ptr_eq(result.field, defaultState.field);
  ck_assert_ptr_eq(result.next, defaultState.next);
  ck_assert_int_eq(result.score, defaultState.score);
  ck_assert_int_eq(result.high_score, defaultState.high_score);
  ck_assert_int_eq(result.level, defaultState.level);
  ck_assert_int_eq(result.speed, defaultState.speed);
  ck_assert_int_eq(result.pause, defaultState.pause);
}
END_TEST

START_TEST(updateCurrentStateValidGame) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);

  GameInfo_t result = updateCurrentState(&game);

  ck_assert_ptr_eq(result.field, game.gameInfo.field);
  ck_assert_ptr_eq(result.next, game.gameInfo.next);
  ck_assert_int_eq(result.score, game.gameInfo.score);
  ck_assert_int_eq(result.high_score, game.gameInfo.high_score);
  ck_assert_int_eq(result.level, game.gameInfo.level);
  ck_assert_int_eq(result.speed, game.gameInfo.speed);
  ck_assert_int_eq(result.pause, game.gameInfo.pause);
  ck_assert_int_eq(game.ticksLeft, 29);

  int code = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
}
END_TEST

Suite *suiteUpdateCurrentState() {
  Suite *suite = suite_create("suite update current state");

  TCase *caseTestsCorrect = tcase_create("Update current state tests");
  tcase_add_test(caseTestsCorrect, updateCurrentStateValidGame);
  suite_add_tcase(suite, caseTestsCorrect);

  TCase *caseTestsIncorrect = tcase_create("Negative create tests");
  tcase_add_test(caseTestsIncorrect, updateCurrentStateNullGame);
  suite_add_tcase(suite, caseTestsIncorrect);

  return suite;
}