#include "tetris_tests.h"

START_TEST(figuresIsNull) {
  int code = TEST_CHECK_CORRECT;
  writingFigureToArray(NULL, NULL, "dir_path", "format", &code);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(dirIsNull) {
  GameFiguresType figures = {0};
  int code = TEST_CHECK_CORRECT;
  writingFigureToArray(NULL, &figures, NULL, "format", &code);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(countIsNegative) {
  GameFiguresType figures = {0};
  InitSettings settings = {
      .dir = "figures_dir", .count = -5, .figureSize = 4, .format = "txt"};

  int code = TEST_CHECK_CORRECT;
  writingFigureToArray(NULL, &figures, settings.dir, settings.format, &code);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(figureSizeIsZero) {
  GameFiguresType figures = {0};
  InitSettings settings = {
      .dir = "figures_dir", .count = 5, .figureSize = 0, .format = "txt"};

  int code = TEST_CHECK_CORRECT;
  writingFigureToArray(NULL, &figures, settings.dir, settings.format, &code);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(formatIsNull) {
  GameFiguresType figures = {0};
  InitSettings settings = {
      .dir = "figures_dir", .count = 5, .figureSize = 4, .format = NULL};

  int code = TEST_CHECK_INCORRECT;
  writingFigureToArray(NULL, &figures, settings.dir, settings.format, &code);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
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

  figures.count = settings.count;
  figures.size = settings.figureSize;

  figures.blocks = (Block **)allocate2DArray(
      figures.count, sizeof(Block) * figures.size * figures.size);
  ck_assert_ptr_nonnull(figures.blocks);

  DIR *directory = opendir(settings.dir);
  if (directory != NULL) {
    int code = TEST_CHECK_CORRECT;
    writingFigureToArray(directory, &figures, settings.dir, settings.format,
                         &code);
    closedir(directory);
    ck_assert_int_eq(code, TEST_CHECK_CORRECT);
    ck_assert_ptr_nonnull(figures.blocks);
    free2DArray((void ***)&(figures.blocks), figures.count);
  } else {
    free2DArray((void ***)&(figures.blocks), figures.count);
  }
}
END_TEST

Suite *suiteWritingFigureToArray() {
  Suite *suite = suite_create("suite writing figure to array");

  TCase *caseTestsFalse = tcase_create("False initialization tests");
  tcase_add_test(caseTestsFalse, figuresIsNull);
  tcase_add_test(caseTestsFalse, dirIsNull);
  tcase_add_test(caseTestsFalse, countIsNegative);
  tcase_add_test(caseTestsFalse, figureSizeIsZero);
  tcase_add_test(caseTestsFalse, formatIsNull);
  suite_add_tcase(suite, caseTestsFalse);

  TCase *caseTestsCorrect = tcase_create("Correct initialization test");
  tcase_add_test(caseTestsCorrect, correctInitialization);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}
