#include "tetris_tests.h"

START_TEST(countScoreGameNull) {
  int code = countScoreTetrisGame(NULL, SAVE_TEMP_DATA);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(countScoreNegativeScore) {
  GameCurrentState game = {0};
  game.gameInfo.score = -1;

  int code = countScoreTetrisGame(&game, SAVE_TEMP_DATA);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(countScoreDataNull) {
  GameCurrentState game = {0};
  game.gameInfo.score = 10;

  int code = countScoreTetrisGame(&game, NULL);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(countScoreOneLine) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  game.gameInfo.high_score = 0;
  for (int j = 0; j < game.gameField.width; j++) {
    game.gameField.cells[0][j].b = 1;
  }

  int code = countScoreTetrisGame(&game, SAVE_TEMP_DATA);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
  ck_assert_int_eq(game.gameInfo.score, 100);

  code = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
  remove(SAVE_TEMP_DATA);
}
END_TEST

START_TEST(countScoreTwoLines) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  game.gameInfo.high_score = 0;
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < game.gameField.width; j++) {
      game.gameField.cells[i][j].b = 1;
    }
  }

  int code = countScoreTetrisGame(&game, SAVE_TEMP_DATA);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
  ck_assert_int_eq(game.gameInfo.score, TWO_LINE_SCORE);

  code = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
  remove(SAVE_TEMP_DATA);
}
END_TEST

START_TEST(countScoreThreeLines) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  game.gameInfo.high_score = 0;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < game.gameField.width; j++) {
      game.gameField.cells[i][j].b = 1;
    }
  }

  int code = countScoreTetrisGame(&game, SAVE_TEMP_DATA);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
  ck_assert_int_eq(game.gameInfo.score, THREE_LINE_SCORE);

  code = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
  remove(SAVE_TEMP_DATA);
}
END_TEST

START_TEST(countScoreUpdateHighScoreAndLevel) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < game.gameField.width; j++) {
      game.gameField.cells[i][j].b = 1;
    }
  }
  game.gameInfo.high_score = 0;
  int code = countScoreTetrisGame(&game, SAVE_TEMP_DATA);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
  ck_assert_int_eq(game.gameInfo.score, FOUR_LINE_SCORE);
  ck_assert_int_eq(game.gameInfo.high_score, FOUR_LINE_SCORE);
  ck_assert_int_eq(game.gameInfo.level, 3);

  game.gameInfo.score += NEXT_LEVEL;
  code = countScoreTetrisGame(&game, SAVE_TEMP_DATA);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
  ck_assert_int_eq(game.gameInfo.level, 4);

  code = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
  remove(SAVE_TEMP_DATA);
}
END_TEST

Suite *suiteCountScoreTetrisGame() {
  Suite *suite = suite_create("suite count score tetris game");

  TCase *caseTestsIncorrect = tcase_create("Negative count score tests");
  tcase_add_test(caseTestsIncorrect, countScoreGameNull);
  tcase_add_test(caseTestsIncorrect, countScoreNegativeScore);
  tcase_add_test(caseTestsIncorrect, countScoreDataNull);
  suite_add_tcase(suite, caseTestsIncorrect);

  TCase *caseTestsCorrect = tcase_create("Positive count score tests");
  tcase_add_test(caseTestsCorrect, countScoreOneLine);
  tcase_add_test(caseTestsCorrect, countScoreTwoLines);
  tcase_add_test(caseTestsCorrect, countScoreThreeLines);
  tcase_add_test(caseTestsCorrect, countScoreUpdateHighScoreAndLevel);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}