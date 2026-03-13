#include "tetris_tests.h"

START_TEST(initializationTetrisFigureSizeZeroOrNegative) {
  GameFigure figure = {0};
  int code;

  code = createTetrisFigure(&figure, 0);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);

  code = createTetrisFigure(&figure, -5);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(initializationTetrisFigureCorrect) {
  GameFigure figure = {0};
  int size = TETRIS_SIZE_FIGURE;
  int code;

  code = createTetrisFigure(&figure, size);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
  ck_assert_int_eq(figure.size, size);
  ck_assert_int_eq(figure.x, 0);
  ck_assert_int_eq(figure.y, 0);
  ck_assert_ptr_nonnull(figure.blocks);

  for (int i = 0; i < size; i++) {
    ck_assert_ptr_nonnull(figure.blocks[i]);
    for (int j = 0; j < size; j++) {
      ck_assert_int_eq(figure.blocks[i][j].b, 0);
    }
  }

  free2DArray((void ***)&(figure.blocks), size);
}
END_TEST

Suite *suiteInitializationTetrisFigure() {
  Suite *suite = suite_create("suite initialization tetris Figure");

  TCase *caseTestsCorrect = tcase_create("Negative create tests");
  tcase_add_test(caseTestsCorrect,
                 initializationTetrisFigureSizeZeroOrNegative);
  suite_add_tcase(suite, caseTestsCorrect);

  TCase *caseTestsIncorrect = tcase_create("Positive create tests");
  tcase_add_test(caseTestsIncorrect, initializationTetrisFigureCorrect);
  suite_add_tcase(suite, caseTestsIncorrect);

  return suite;
}