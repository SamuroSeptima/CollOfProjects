#include "tetris_tests.h"

START_TEST(initializationSpawnFiguresGameNull) {
  int code = spawnFigureLogicAndCalculateNext(NULL);
  ck_assert_int_eq(code, TEST_CHECK_INCORRECT);
}
END_TEST

START_TEST(initializationSpawnFiguresCorrect) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);

  int code = spawnFigureLogicAndCalculateNext(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);

  ck_assert_int_eq(game.signalState, SPAWN_FSM);
  ck_assert_int_eq(game.currentFigure.size, game.allFigurest.size);
  ck_assert_ptr_nonnull(game.currentFigure.blocks);
  for (int i = 0; i < game.currentFigure.size; i++) {
    ck_assert_ptr_nonnull(game.currentFigure.blocks[i]);
  }

  code = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
}
END_TEST

START_TEST(initializationSpawnFiguresWithExistingFigure) {
  GameCurrentState game = {0};
  InitSettings settings = {.fieldWidth = TETRIS_WIDTH_FIELD,
                           .fieldHeight = TETRIS_HEIGHT_FIELD,
                           .figureSize = TETRIS_SIZE_FIGURE,
                           .dir = PATH_TO_FIGURES_DIR,
                           .format = FORMAT_FILE_FIGURES,
                           .count = COUNT_TYPE_FIGURES};
  initializationTetrisGame(&game, &settings);

  int size = TETRIS_SIZE_FIGURE;
  game.currentFigure.size = size;
  game.currentFigure.blocks = malloc(size * sizeof(Block *));
  for (int i = 0; i < size; i++) {
    game.currentFigure.blocks[i] = malloc(size * sizeof(Block));
    for (int j = 0; j < size; j++) {
      game.currentFigure.blocks[i][j].b = i * size + j + 1;
    }
  }

  int code = spawnFigureLogicAndCalculateNext(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);

  ck_assert_int_eq(game.signalState, SPAWN_FSM);
  ck_assert_int_eq(game.currentFigure.size, game.allFigurest.size);
  ck_assert_ptr_nonnull(game.currentFigure.blocks);
  for (int i = 0; i < game.currentFigure.size; i++) {
    ck_assert_ptr_nonnull(game.currentFigure.blocks[i]);
  }

  code = freeMemoryTetrisGame(&game);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
}
END_TEST

Suite *suiteInitializationSpawnFigures() {
  Suite *suite = suite_create("suite initialization spawn figures");

  TCase *caseTestsIncorrect = tcase_create("Negative create tests");
  tcase_add_test(caseTestsIncorrect, initializationSpawnFiguresGameNull);
  suite_add_tcase(suite, caseTestsIncorrect);

  TCase *caseTestsCorrect = tcase_create("Positive create tests");
  tcase_add_test(caseTestsCorrect, initializationSpawnFiguresCorrect);
  tcase_add_test(caseTestsCorrect,
                 initializationSpawnFiguresWithExistingFigure);
  suite_add_tcase(suite, caseTestsCorrect);

  return suite;
}
