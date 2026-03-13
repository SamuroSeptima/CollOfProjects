#include "tetris_tests.h"

START_TEST(saveHighScoreValid) {
  int high_score = 12345;
  char *filePath = CORRECT_SCORE_FOR_SAVE;

  int result = saveHighScore(high_score, filePath);
  ck_assert_int_eq(result, TEST_CHECK_CORRECT);

  FILE *file = fopen(filePath, "r");
  ck_assert_ptr_nonnull(file);
  int read_score;
  fscanf(file, "%d", &read_score);
  fclose(file);
  ck_assert_int_eq(read_score, high_score);

  remove(filePath);
}
END_TEST

START_TEST(saveHighScoreNegative) {
  int high_score = -12345;
  char *filePath = CORRECT_SCORE_FOR_SAVE;

  int result = saveHighScore(high_score, filePath);
  ck_assert_int_eq(result, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(saveHighScoreNullPath) {
  int high_score = 12345;

  int result = saveHighScore(high_score, NULL);
  ck_assert_int_eq(result, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(saveHighScoreInvalidPath) {
  int high_score = 12345;
  char *filePath = "/invalid/path/test_score.txt";

  int result = saveHighScore(high_score, filePath);
  ck_assert_int_eq(result, TEST_CHECK_INCORRECT);
}
END_TEST

Suite *suiteSaveHighScore() {
  Suite *suite = suite_create("suite save high score");

  TCase *caseTestsCorrect = tcase_create("Save high score with valid data");
  tcase_add_test(caseTestsCorrect, saveHighScoreValid);
  suite_add_tcase(suite, caseTestsCorrect);

  TCase *caseTestsIncorrect = tcase_create("Save high score with invalid data");
  tcase_add_test(caseTestsIncorrect, saveHighScoreNegative);
  tcase_add_test(caseTestsIncorrect, saveHighScoreNullPath);
  tcase_add_test(caseTestsIncorrect, saveHighScoreInvalidPath);
  suite_add_tcase(suite, caseTestsIncorrect);

  return suite;
}
