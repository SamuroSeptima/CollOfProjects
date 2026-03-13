/**
 * @file userInput.c
 * @ingroup GameLogicTetris
 * @brief Функции отвечающие за основную логику игры
 */

#include "../include/tetris.h"

/**
 * @ingroup GameLogicTetris
 * @brief Обработка пользовательского ввода в игре Tetris.
 *
 * Эта функция обрабатывает пользовательский ввод в игре Tetris, выполняя
 * соответствующее действие в зависимости от переданного пользователем действия
 * (userAction). Действие определяется с использованием конечного автомата
 * (finalStateMachineMatrix), который зависит от текущего состояния игры
 * (game->signalState).
 *
 * @param game Текущее состояние игры Tetris.
 * @param userAction Действие пользователя.
 * @param finalStateMachineMatrix Матрица конечного автомата для обработки
 * действий.
 * @param hold Флаг, указывающий на удержание.
 * @return Возвращает S21_CORRECT_COMPLETE (0) в случае успешной обработки,
 *         S21_INCORRECT_COMPLETE в случае ошибки.
 */
int userInput(GameCurrentState *game, UserAction_t userAction,
              action **finalStateMachineMatrix, bool hold) {
  int code = S21_CORRECT_COMPLETE;

  if (game == NULL || userAction > FSM_ACTION || userAction < 0) {
    code = S21_INCORRECT_COMPLETE;
  }

  action act = NULL;

  if (code == S21_CORRECT_COMPLETE) {
    act = getFinalStateMachineAction(finalStateMachineMatrix, game->signalState,
                                     userAction);

    if (hold) hold = 1;

    if (act != NULL) {
      act(game);
    }
  }

  return code;
}