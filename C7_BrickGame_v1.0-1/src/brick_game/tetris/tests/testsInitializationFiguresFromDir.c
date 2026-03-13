#include "tetris_tests.h"

START_TEST(figuresIsNull) {
  InitSettings settings = {
      .dir = "figures_dir", .count = 5, .figureSize = 4, .format = "tetris"};

  int code = initializationAllFiguresFromDir(NULL, &settings);

  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(dirIsNull) {
  GameFiguresType figures = {0};
  InitSettings settings = {
      .dir = NULL, .count = 5, .figureSize = 4, .format = "tetris"};

  int code = initializationAllFiguresFromDir(&figures, &settings);

  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(countIsNegative) {
  GameFiguresType figures = {0};
  InitSettings settings = {
      .dir = "figures_dir", .count = -5, .figureSize = 4, .format = "tetris"};

  int code = initializationAllFiguresFromDir(&figures, &settings);

  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(figureSizeIsZero) {
  GameFiguresType figures = {0};
  InitSettings settings = {
      .dir = "figures_dir", .count = 5, .figureSize = 0, .format = "tetris"};

  int code = initializationAllFiguresFromDir(&figures, &settings);

  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(formatIsNull) {
  GameFiguresType figures = {0};
  InitSettings settings = {
      .dir = "figures_dir", .count = 5, .figureSize = 4, .format = NULL};

  int code = initializationAllFiguresFromDir(&figures, &settings);

  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(countNotEqualIndex) {
  GameFiguresType figures = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = 15};

  int code = initializationAllFiguresFromDir(&figures, &settings);

  ck_assert_int_eq(code, S21_INCORRECT_COMPLETE);
  ck_assert_ptr_null(figures.blocks);
}
END_TEST

START_TEST(nonExistentDirectory) {
  GameFiguresType figures = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = "non_existent_directory",
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};

  int code = initializationAllFiguresFromDir(&figures, &settings);

  ck_assert_int_eq(code, S21_INCORRECT_COMPLETE);
  ck_assert_ptr_null(figures.blocks);
}
END_TEST

START_TEST(correctInitialization) {
  GameFiguresType figures = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};

  int code = initializationAllFiguresFromDir(&figures, &settings);

  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
  ck_assert_ptr_nonnull(figures.blocks);

  free2DArray((void ***)&(figures.blocks), figures.count);
}
END_TEST

Suite *suiteInitializationAllFiguresFromDir() {
  Suite *suite =
      suite_create("suite initialization all figures from directory");

  TCase *caseTestsFalse = tcase_create("False initialization tests");
  tcase_add_test(caseTestsFalse, figuresIsNull);
  tcase_add_test(caseTestsFalse, dirIsNull);
  tcase_add_test(caseTestsFalse, countIsNegative);
  tcase_add_test(caseTestsFalse, figureSizeIsZero);
  tcase_add_test(caseTestsFalse, formatIsNull);
  tcase_add_test(caseTestsFalse, nonExistentDirectory);
  tcase_add_test(caseTestsFalse, countNotEqualIndex);
  suite_add_tcase(suite, caseTestsFalse);

  TCase *caseTestsCorrect = tcase_create("Correct initialization test");
  tcase_add_test(caseTestsCorrect, correctInitialization);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}