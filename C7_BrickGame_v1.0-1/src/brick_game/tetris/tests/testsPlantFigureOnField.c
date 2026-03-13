#include "tetris_tests.h"

START_TEST(plantFigureOnFieldValid) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  spawnFigureLogicAndCalculateNext(&game);

  int code = plantFigureOnField(&game);
  ck_assert_int_eq(code, S21_CORRECT_COMPLETE);

  for (int i = 0; i < game.currentFigure.size; i++) {
    for (int j = 0; j < game.currentFigure.size; j++) {
      int fx = game.currentFigure.x + j;
      int fy = game.currentFigure.y + i;
      if (fx >= 0 && fx < game.gameField.width && fy >= 0 &&
          fy < game.gameField.height) {
        ck_assert_int_eq(game.gameField.cells[fy][fx].b,
                         game.currentFigure.blocks[i][j].b);
      }
    }
  }

  int freeCode = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(freeCode, TEST_CHECK_CORRECT);
}
END_TEST

START_TEST(plantFigureOnFieldNullGame) {
  int code = plantFigureOnField(NULL);
  ck_assert_int_eq(code, S21_INCORRECT_COMPLETE);
}
END_TEST

Suite *suitePlantFigureOnField() {
  Suite *suite = suite_create("suite plant figure on field");

  TCase *caseTestsCorrect = tcase_create("Plant figure on field tests");
  tcase_add_test(caseTestsCorrect, plantFigureOnFieldValid);
  suite_add_tcase(suite, caseTestsCorrect);

  TCase *caseTestsIncorrect = tcase_create("Null ref create tests");
  tcase_add_test(caseTestsIncorrect, plantFigureOnFieldNullGame);
  suite_add_tcase(suite, caseTestsIncorrect);

  return suite;
}
