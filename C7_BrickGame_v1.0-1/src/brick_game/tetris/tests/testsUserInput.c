#include "tetris_tests.h"

START_TEST(userInputNullGame) {
  action **finalStateMachineMatrix = NULL;

  int code = userInput(NULL, Right, finalStateMachineMatrix, false);

  ck_assert_int_eq(code, S21_INCORRECT_COMPLETE);
}
END_TEST

START_TEST(userInputInvalidActionNegative) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  action **finalStateMachineMatrix = createFinalStateMachineMatrix();
  int code = userInput(&game, -1, finalStateMachineMatrix, false);

  ck_assert_int_eq(code, S21_INCORRECT_COMPLETE);

  int freeCode = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(freeCode, TEST_CHECK_CORRECT);
  freeCode = freeFinalStateMachineMatrix(&finalStateMachineMatrix);
  ck_assert_int_eq(freeCode, TEST_CHECK_CORRECT);
}
END_TEST

START_TEST(userInputValidAction) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  action **finalStateMachineMatrix = createFinalStateMachineMatrix();
  int code = userInput(&game, Terminate, finalStateMachineMatrix, false);

  ck_assert_int_eq(code, S21_CORRECT_COMPLETE);

  ck_assert_int_eq(game.signalState, TERMINATE_FSM);

  int freeCode = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(freeCode, TEST_CHECK_CORRECT);
  freeCode = freeFinalStateMachineMatrix(&finalStateMachineMatrix);
  ck_assert_int_eq(freeCode, TEST_CHECK_CORRECT);
}
END_TEST

Suite *suiteUserInput() {
  Suite *suite = suite_create("suite user input");

  TCase *caseTestsCorrect = tcase_create("User input valid tests");
  tcase_add_test(caseTestsCorrect, userInputValidAction);
  suite_add_tcase(suite, caseTestsCorrect);

  TCase *caseTestsIncorrect = tcase_create("User input null game tests");
  tcase_add_test(caseTestsCorrect, userInputInvalidActionNegative);
  tcase_add_test(caseTestsCorrect, userInputNullGame);
  suite_add_tcase(suite, caseTestsIncorrect);

  return suite;
}
