#include "tetris_tests.h"

START_TEST(updateTetrisFieldValid) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  spawnFigureLogicAndCalculateNext(&game);

  plantFigureOnField(&game);

  int code = updateTetrisField(&game);
  ck_assert_int_eq(code, S21_CORRECT_COMPLETE);

  for (int i = 0; i < game.gameField.height; i++) {
    for (int j = 0; j < game.gameField.width; j++) {
      int expectedSym = 0;
      int x = j - game.currentFigure.x;
      int y = i - game.currentFigure.y;
      if (x >= 0 && x < game.currentFigure.size && y >= 0 &&
          y < game.currentFigure.size) {
        if (game.currentFigure.blocks[y][x].b != 0) {
          expectedSym = game.currentFigure.blocks[y][x].b;
        }
      } else {
        expectedSym = game.gameField.cells[i][j].b;
      }
      ck_assert_int_eq(game.gameInfo.field[i][j], expectedSym);
    }
  }

  int freeCode = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(freeCode, TEST_CHECK_CORRECT);
}
END_TEST

START_TEST(updateTetrisFieldNullGame) {
  int code = updateTetrisField(NULL);
  ck_assert_int_eq(code, S21_INCORRECT_COMPLETE);
}
END_TEST

Suite *suiteUpdateTetrisField() {
  Suite *suite = suite_create("suite update Tetris field");

  TCase *caseTestsCorrect = tcase_create("Update Tetris field tests");
  tcase_add_test(caseTestsCorrect, updateTetrisFieldValid);
  suite_add_tcase(suite, caseTestsCorrect);

  TCase *caseTestsIncorrect = tcase_create("Null ref create tests");
  tcase_add_test(caseTestsIncorrect, updateTetrisFieldNullGame);
  suite_add_tcase(suite, caseTestsIncorrect);

  return suite;
}
