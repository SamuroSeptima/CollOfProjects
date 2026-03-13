#include "tetris_tests.h"

START_TEST(rotationTetFigureNullGame) {
  GameFigure *rotatedFigure = rotationTetFigure(NULL);
  ck_assert_ptr_null(rotatedFigure);
}
END_TEST

START_TEST(rotationTetFigureValid) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  spawnFigureLogicAndCalculateNext(&game);

  int size = game.allFigurest.size;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      game.currentFigure.blocks[i][j].b = i * size + j + 1;
    }
  }

  GameFigure *rotatedFigure = rotationTetFigure(&game);
  ck_assert_ptr_nonnull(rotatedFigure);

  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      ck_assert_int_eq(rotatedFigure->blocks[i][j].b,
                       game.currentFigure.blocks[size - 1 - j][i].b);
    }
  }

  free2DArray((void ***)&(rotatedFigure->blocks), rotatedFigure->size);
  free(rotatedFigure);

  int freeCode = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(freeCode, TEST_CHECK_CORRECT);
}
END_TEST

Suite *suiteRotationTetFigure() {
  Suite *suite = suite_create("suite rotation tet figure");

  TCase *caseTestsCorrect = tcase_create("Rotation tet figure valid tests");
  tcase_add_test(caseTestsCorrect, rotationTetFigureValid);
  suite_add_tcase(suite, caseTestsCorrect);

  TCase *caseTestsIncorrect =
      tcase_create("Rotation tet figure null game tests");
  tcase_add_test(caseTestsIncorrect, rotationTetFigureNullGame);
  suite_add_tcase(suite, caseTestsIncorrect);

  return suite;
}
