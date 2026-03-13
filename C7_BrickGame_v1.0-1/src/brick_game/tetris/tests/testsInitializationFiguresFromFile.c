#include "tetris_tests.h"

START_TEST(sizeIsZero) {
  Block block[4];
  int code = TEST_CHECK_CORRECT;
  initializationFiguresFromFile(block, "figures/i_shape.tetris", 0, &code);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(blockIsNull) {
  int code = TEST_CHECK_CORRECT;
  initializationFiguresFromFile(NULL, CORRECT_FIGURE, 4, &code);
  ck_assert_int_eq(code, S21_INCORRECT_COMPLETE);
}
END_TEST

START_TEST(filepathIsNull) {
  Block block[4];
  int code = TEST_CHECK_CORRECT;
  initializationFiguresFromFile(block, NULL, 4, &code);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(correctInitialization) {
  int size = 5;
  Block **blocks = (Block **)allocate2DArray(size, size * size * sizeof(Block));
  ck_assert_ptr_nonnull(blocks);

  int code = TEST_CHECK_CORRECT;
  initializationFiguresFromFile(blocks[0], CORRECT_FIGURE, size, &code);

  ck_assert_int_eq(code, TEST_CHECK_CORRECT);

  free2DArray((void ***)&(blocks), size);
}
END_TEST

START_TEST(incorrectFile) {
  int size = 5;
  Block **blocks = (Block **)allocate2DArray(size, size * size * sizeof(Block));
  ck_assert_ptr_nonnull(blocks);
  int code = TEST_CHECK_CORRECT;
  initializationFiguresFromFile(blocks[0], UNCORRECT_FIGURE, size, &code);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);

  free2DArray((void ***)&(blocks), size);
}
END_TEST

START_TEST(unknownFile) {
  int size = 5;
  Block **blocks = (Block **)allocate2DArray(size, size * size * sizeof(Block));
  ck_assert_ptr_nonnull(blocks);
  int code = TEST_CHECK_CORRECT;
  initializationFiguresFromFile(blocks[0], "unknown", size, &code);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);

  free2DArray((void ***)&(blocks), size);
}
END_TEST

Suite *suiteInitializationFiguresFromFile() {
  Suite *suite = suite_create("suite initialization figures from file");

  TCase *caseTestsFalse = tcase_create("False initialization tests");
  tcase_add_test(caseTestsFalse, sizeIsZero);
  tcase_add_test(caseTestsFalse, blockIsNull);
  tcase_add_test(caseTestsFalse, filepathIsNull);
  tcase_add_test(caseTestsFalse, incorrectFile);
  tcase_add_test(caseTestsFalse, unknownFile);
  suite_add_tcase(suite, caseTestsFalse);

  TCase *caseTestsCorrect = tcase_create("Correct initialization test");
  tcase_add_test(caseTestsCorrect, correctInitialization);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}
