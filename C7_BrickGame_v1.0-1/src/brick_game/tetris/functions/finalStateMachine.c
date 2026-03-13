/**
 * @file finalStateMachine.c
 * @ingroup FinalStateMachineContainer
 * @brief Функции для инициализации, получения и очищения конечного автомата
 */

#include "../include/tetris.h"

/**
 * @ingroup FinalStateMachineContainer
 * @brief Создает матрицу конечных автоматов для управления логикой игры.
 *
 * Выделяет память под матрицу и инициализирует ее функциями, соответствующими
 * различным состояниям и действиям в игре Tetris.
 *
 * @return Указатель на созданную матрицу конечных автоматов.
 */
action **createFinalStateMachineMatrix() {
  action **finalStateMachineMatrix =
      (action **)allocate2DArray(FSM_ACTION, sizeof(action) * FSM_STATES);

  if (finalStateMachineMatrix != NULL) {
    action fsm_init[FSM_ACTION][FSM_STATES] = {
        // None  Start Pause Term  Left  Right Up    Down  Action
        {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL},  // NONE_FSM
        {NULL, startFinalState, NULL, terminateFinalState, NULL, NULL, NULL,
         NULL, NULL},  // START_FSM
        {NULL, NULL, pauseFinalState, terminateFinalState, NULL, NULL, NULL,
         NULL, NULL},  // PAUSE_FSM
        {NULL, NULL, NULL, terminateFinalState, NULL, NULL, NULL, NULL,
         NULL},  // SPAWN_FSM
        {NULL, NULL, pauseFinalState, terminateFinalState, leftFinalState,
         rightFinalState, upFinalState, downFinalState,
         actionFinalState},  // MOVING_FSM
        {NULL, NULL, NULL, terminateFinalState, NULL, NULL, NULL, NULL,
         NULL},  // SHIFTING_FSM
        {NULL, NULL, NULL, terminateFinalState, NULL, NULL, NULL, NULL,
         NULL},  // CONNECT_FSM
        {NULL, startFinalState, NULL, terminateFinalState, NULL, NULL, NULL,
         NULL, NULL}  // GAMEOVER_FSM
    };

    for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 9; j++) {
        finalStateMachineMatrix[i][j] = fsm_init[i][j];
      }
    }
  }

  return finalStateMachineMatrix;
}

/**
 * @ingroup FinalStateMachineContainer
 * @brief Получает действие из матрицы конечных автоматов для заданного
 * состояния и действия пользователя.
 *
 * Извлекает функцию (действие) из матрицы конечных автоматов, соответствующую
 * текущему состоянию и действию пользователя.
 *
 * @param finalStateMachineMatrix Указатель на матрицу конечных автоматов.
 * @param state Текущее состояние конечного автомата.
 * @param userAction Действие пользователя.
 * @return Функция (действие) из матрицы конечных автоматов.
 *         Возвращает NULL, если состояние или действие пользователя выходят за
 * пределы допустимых значений.
 */
action getFinalStateMachineAction(action **finalStateMachineMatrix,
                                  FinalStateMachine state,
                                  UserAction_t userAction) {
  const int maxStates = FSM_ACTION;
  const int maxActions = FSM_STATES;
  int stateAction = (int)state;
  int playerAction = (int)userAction;
  if (stateAction >= 0 && stateAction < maxStates && playerAction >= 0 &&
      playerAction < maxActions) {
    return finalStateMachineMatrix[stateAction][playerAction];
  } else {
    return NULL;
  }
}

/**
 * @ingroup FinalStateMachineContainer
 * @brief Очищает память, выделенную на матрицу конечных автоматов.
 *
 * Проверяет, что матрица конечных автоматов существует и очищает память.
 *
 * @param finalStateMachineMatrix Указатель на матрицу конечных автоматов.
 * @return Возвращает сигнал 0 при успешной очистке и сигнал 1, если структура
 * была NULL.
 */
int freeFinalStateMachineMatrix(action ***finalStateMachineMatrix) {
  if (finalStateMachineMatrix == NULL || *finalStateMachineMatrix == NULL) {
    return S21_INCORRECT_COMPLETE;
  }
  free2DArray((void ***)finalStateMachineMatrix, FSM_ACTION);
  return S21_CORRECT_COMPLETE;
}
