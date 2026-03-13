#include "tetris_tests.h"

START_TEST(incorrectDataUnknownReference) {
  char *incorrectData = NULL;
  int code = loadHighScore(incorrectData);

  ck_assert_int_eq(code, TEST_OTHER_ERROR);
}
END_TEST

START_TEST(incorrectDataInFileReference) {
  char *incorrectData = UNCORRECT_SCORE;

  int code = loadHighScore(incorrectData);

  ck_assert_int_eq(code, TEST_OTHER_ERROR);
}
END_TEST

START_TEST(negativeScoreInFile) {
  char *incorrectData = UNCORRECT_SCORE_NEGATIVE;

  int code = loadHighScore(incorrectData);

  ck_assert_int_eq(code, TEST_OTHER_ERROR);
}
END_TEST

START_TEST(correctDataInFileReference) {
  char *correctData = CORRECT_SCORE;

  int code = loadHighScore(correctData);

  ck_assert_ldouble_ge(code, TEST_CHECK_CORRECT);
}
END_TEST

START_TEST(fileWithScoreWasntCreate) {
  char *unknownData = "data_empty.data";
  int code = loadHighScore(unknownData);

  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
}
END_TEST

Suite *suiteLoadDataScore() {
  Suite *suite = suite_create("suite load saved data score");

  TCase *caseTestsIncorrect = tcase_create("Incorrect load data tests");
  tcase_add_test(caseTestsIncorrect, incorrectDataInFileReference);
  tcase_add_test(caseTestsIncorrect, incorrectDataUnknownReference);
  tcase_add_test(caseTestsIncorrect, negativeScoreInFile);
  suite_add_tcase(suite, caseTestsIncorrect);

  TCase *caseTestsCorrect = tcase_create("Correct load data tests");
  tcase_add_test(caseTestsCorrect, correctDataInFileReference);
  tcase_add_test(caseTestsCorrect, fileWithScoreWasntCreate);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}