#include "tetris_tests.h"

START_TEST(collisionGameNull) {
  int code = collisionTetrisFigures(NULL);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(collisionNoCollision) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  spawnFigureLogicAndCalculateNext(&game);

  game.currentFigure.x = 3;
  game.currentFigure.y = 3;
  for (int i = 0; i < game.currentFigure.size; i++) {
    for (int j = 0; j < game.currentFigure.size; j++) {
      game.currentFigure.blocks[i][j].b = 1;
    }
  }

  int code = collisionTetrisFigures(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);

  code = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
}
END_TEST

START_TEST(collisionWithBoundary) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  spawnFigureLogicAndCalculateNext(&game);

  game.currentFigure.x = -1;
  game.currentFigure.y = 3;
  for (int i = 0; i < game.currentFigure.size; i++) {
    for (int j = 0; j < game.currentFigure.size; j++) {
      game.currentFigure.blocks[i][j].b = 1;
    }
  }

  int code = collisionTetrisFigures(&game);
  ck_assert_int_eq(code, S21_COLLISION);

  code = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
}
END_TEST

START_TEST(collisionWithBlocks) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);
  spawnFigureLogicAndCalculateNext(&game);

  game.currentFigure.x = 3;
  game.currentFigure.y = 3;
  for (int i = 0; i < game.currentFigure.size; i++) {
    for (int j = 0; j < game.currentFigure.size; j++) {
      game.currentFigure.blocks[i][j].b = 1;
    }
  }

  game.gameField.cells[5][5].b = 1;

  int code = collisionTetrisFigures(&game);
  ck_assert_int_eq(code, S21_COLLISION);

  code = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
}
END_TEST

Suite *suiteCollisionTetrisFigures() {
  Suite *suite = suite_create("suite collision tetris figures");

  TCase *caseTestsIncorrect = tcase_create("Negative collision tests");
  tcase_add_test(caseTestsIncorrect, collisionGameNull);
  suite_add_tcase(suite, caseTestsIncorrect);

  TCase *caseTestsCorrect = tcase_create("Positive collision tests");
  tcase_add_test(caseTestsCorrect, collisionNoCollision);
  tcase_add_test(caseTestsCorrect, collisionWithBoundary);
  tcase_add_test(caseTestsCorrect, collisionWithBlocks);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}
