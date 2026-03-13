#include "tetris_tests.h"

START_TEST(fillFieldsEmptySymbolsBlocksNull) {
  Block **blocks = NULL;
  int **arrayField = NULL;
  int width = 10;
  int height = 10;

  int code = fillFieldsEmptySymbols(blocks, arrayField, width, height);

  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(fillFieldsEmptySymbolsArrayFieldNull) {
  Block **blocks = malloc(10 * sizeof(Block *));
  int **arrayField = NULL;
  int width = 10;
  int height = 10;

  int code = fillFieldsEmptySymbols(blocks, arrayField, width, height);

  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);

  free(blocks);
}
END_TEST

START_TEST(fillFieldsEmptySymbolsWidthInvalid) {
  Block **blocks = malloc(10 * sizeof(Block *));
  int **arrayField = malloc(10 * sizeof(int *));
  int width = 0;
  int height = 10;

  int code = fillFieldsEmptySymbols(blocks, arrayField, width, height);

  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);

  free(blocks);
  free(arrayField);
}
END_TEST

START_TEST(fillFieldsEmptySymbolsHeightInvalid) {
  Block **blocks = malloc(10 * sizeof(Block *));
  int **arrayField = malloc(10 * sizeof(int *));
  int width = 10;
  int height = 0;

  int code = fillFieldsEmptySymbols(blocks, arrayField, width, height);

  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);

  free(blocks);
  free(arrayField);
}
END_TEST

START_TEST(fillFieldsEmptySymbolsCorrect) {
  int size, width, height;
  size = width = height = 10;

  Block **blocks = (Block **)allocate2DArray(height, sizeof(Block *) * size);
  int **arrayField = (int **)allocate2DArray(height, sizeof(int *) * size);

  int code = fillFieldsEmptySymbols(blocks, arrayField, width, height);

  ck_assert_int_eq(code, TEST_CHECK_CORRECT);

  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      ck_assert_int_eq(blocks[i][j].b, 0);
      ck_assert_int_eq(arrayField[i][j], 0);
    }
  }

  free2DArray((void ***)&blocks, size);
  free2DArray((void ***)&arrayField, size);
}
END_TEST

Suite *suiteFillFieldsEmptySymbols() {
  Suite *suite = suite_create("suite fill fields empty symbols");

  TCase *caseTestsFalse = tcase_create("False fill tests");
  tcase_add_test(caseTestsFalse, fillFieldsEmptySymbolsBlocksNull);
  tcase_add_test(caseTestsFalse, fillFieldsEmptySymbolsArrayFieldNull);
  tcase_add_test(caseTestsFalse, fillFieldsEmptySymbolsWidthInvalid);
  tcase_add_test(caseTestsFalse, fillFieldsEmptySymbolsHeightInvalid);
  suite_add_tcase(suite, caseTestsFalse);

  TCase *caseTestsCorrect = tcase_create("Correct fill tests");
  tcase_add_test(caseTestsCorrect, fillFieldsEmptySymbolsCorrect);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}