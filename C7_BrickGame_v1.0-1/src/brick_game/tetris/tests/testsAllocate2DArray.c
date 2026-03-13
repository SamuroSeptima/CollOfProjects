#include "tetris_tests.h"

START_TEST(allocate2DArrayCorrect) {
  int size = TETRIS_SIZE_FIGURE;
  size_t elementSize = sizeof(int *);

  void **array = allocate2DArray(size, elementSize);

  ck_assert_ptr_nonnull(array);

  for (int i = 0; i < size; ++i) {
    ck_assert_ptr_nonnull(array[i]);
  }

  free2DArray(&array, size);
}
END_TEST

START_TEST(allocate2DArrayIncorrectSize) {
  int size = 0;
  size_t elementSize = sizeof(int *);

  void **array = allocate2DArray(size, elementSize);

  ck_assert_ptr_null(array);
}
END_TEST

Suite *suiteAllocate2DArray() {
  Suite *suite = suite_create("suite allocate 2D array");

  TCase *caseTestsCorrect = tcase_create("Correct allocation tests");
  tcase_add_test(caseTestsCorrect, allocate2DArrayCorrect);
  suite_add_tcase(suite, caseTestsCorrect);

  TCase *caseTestsIncorrect = tcase_create("Incorrect allocation tests");
  tcase_add_test(caseTestsIncorrect, allocate2DArrayIncorrectSize);
  suite_add_tcase(suite, caseTestsIncorrect);

  return suite;
}
