#include "tetris_tests.h"

START_TEST(free2DArrayCorrect) {
  int rows = 5;
  size_t elementSize = sizeof(int);

  void **array = allocate2DArray(rows, elementSize);
  ck_assert_ptr_nonnull(array);

  for (int i = 0; i < rows; ++i) {
    ck_assert_ptr_nonnull(array[i]);
  }

  free2DArray(&array, rows);

  ck_assert_ptr_null(array);
}
END_TEST

Suite *suiteFree2DArray() {
  Suite *suite = suite_create("suite free 2D array");

  TCase *caseTestsCorrect = tcase_create("Correct free tests");
  tcase_add_test(caseTestsCorrect, free2DArrayCorrect);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}