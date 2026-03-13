#include "tetris_tests.h"

int main() { runAllSuiteTests(); }

void runAllSuiteTests() {
  Suite *matrixArrayCaseTests[] = {suiteInitializationTetrisGame(),
                                   suiteInitializationTetrisField(),
                                   suiteInitializationGameSettings(),
                                   suiteFillFieldsEmptySymbols(),
                                   suiteInitializationAllFiguresFromDir(),
                                   suiteWritingFigureToArray(),
                                   suiteInitializationFiguresFromFile(),
                                   suiteFreeMemoryTetrisGame(),
                                   suiteFreeMemoryCLIGameInfo(),
                                   suiteAllocate2DArray(),
                                   suiteFree2DArray(),
                                   suiteLoadDataScore(),
                                   suiteSaveHighScore(),
                                   suiteInitializationTetrisFigure(),
                                   suiteInitializationSpawnFigures(),
                                   suiteUpdateNextFigureDisplay(),
                                   suiteEraseGameFieldLines(),
                                   suiteCountScoreTetrisGame(),
                                   suiteCollisionTetrisFigures(),
                                   suiteFinalStateMachine(),
                                   suiteFinalStates(),
                                   suiteUpdateCurrentState(),
                                   suitePlantFigureOnField(),
                                   suiteUpdateTetrisField(),
                                   suiteUserInput(),
                                   suiteHandleRotation(),
                                   suiteRotationTetFigure(),
                                   NULL};

  for (int i = 0; matrixArrayCaseTests[i] != NULL; i++) {
    runSuiteTest(matrixArrayCaseTests[i]);
  }
}

void runSuiteTest(Suite *test) {
  SRunner *sr = srunner_create(test);
  srunner_run_all(sr, CK_NORMAL);

  int numFailed = srunner_ntests_failed(sr);
  if (numFailed == 0) {
    printf("Все тесты были пройдены!\n");
  } else {
    printf("Тест был не пройден (провал): %d\n", numFailed);
  }

  srunner_free(sr);
}