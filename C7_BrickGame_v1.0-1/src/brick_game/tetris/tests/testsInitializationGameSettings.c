#include "tetris_tests.h"

START_TEST(settingsWasNullReference) {
  GameCurrentState *game = NULL;

  int code = initializationGameSettings(game);

  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(fieldsWasNullReference) {
  GameCurrentState game = {0};
  game.gameField.width = 10;
  game.gameField.height = 10;
  game.allFigurest.count = 5;

  int code = initializationGameSettings(&game);

  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(uncorrectDataFields) {
  GameCurrentState game = {0};
  game.gameField.width = 10;
  game.gameField.height = 10;
  game.allFigurest.count = 5;

  int code = initializationGameField(&game);

  game.gameField.width = -10;
  game.gameField.height = 0;

  code = initializationGameSettings(&game);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
  game.gameField.width = 10;
  game.gameField.height = 10;
  freeMemoryTetrisGame(&game);
}
END_TEST

START_TEST(gameSettingsCorrectInitialize) {
  GameCurrentState game = {0};
  game.gameField.width = 10;
  game.gameField.height = 10;
  game.allFigurest.count = 5;
  int code = initializationGameField(&game);
  code = initializationGameSettings(&game);

  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
  ck_assert_int_eq(game.gameInfo.score, 0);
  ck_assert_int_eq(game.gameInfo.speed, 1);
  ck_assert_int_eq(game.gameInfo.level, 1);
  ck_assert_int_eq(game.gameInfo.pause, false);
  ck_assert_int_eq(game.stateAction, false);
  ck_assert(game.nextFigureId >= 0 &&
            game.nextFigureId < game.allFigurest.count);

  freeMemoryTetrisGame(&game);
}
END_TEST

Suite *suiteInitializationGameSettings() {
  Suite *suite = suite_create("suite initialization game settings");

  TCase *caseTestsFalse = tcase_create("False initialization tests");
  tcase_add_test(caseTestsFalse, settingsWasNullReference);
  tcase_add_test(caseTestsFalse, fieldsWasNullReference);
  tcase_add_test(caseTestsFalse, uncorrectDataFields);
  tcase_add_test(caseTestsFalse, gameSettingsCorrectInitialize);
  suite_add_tcase(suite, caseTestsFalse);

  TCase *caseTestsCorrect = tcase_create("Correct initialization tests");
  tcase_add_test(caseTestsCorrect, gameSettingsCorrectInitialize);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}
