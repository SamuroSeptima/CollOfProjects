/**
 * @file gameUpdateCurrentState.c
 * @ingroup GameLogicTetris
 * @brief Функции отвечающие за основную логику игры
 */

#include "../include/tetris.h"

/**
 * @ingroup GameLogicTetris
 * @brief Обновление текущего состояния игры.
 *
 * Эта функция обновляет информацию о текущем состоянии игры, включая игровое
 * поле, счет, уровень, скорость и другие параметры. Она также управляет игровым
 * процессом, уменьшая количество оставшихся тиков до следующего действия.
 *
 * @param game Указатель на текущее состояние игры.
 * @return Текущая информация о состоянии игры GameInfo_t.
 */
GameInfo_t updateCurrentState(GameCurrentState *game) {
  if (game == NULL || &game->gameInfo == NULL) {
    GameInfo_t errorState = {0};
    return errorState;
  }
  GameInfo_t currentGameInfoState = {0};

  if (game->signalState != TERMINATE_FSM) {
    game->ticksLeft--;

    updateTetrisField(game);

    currentGameInfoState.field = game->gameInfo.field;
    currentGameInfoState.high_score = game->gameInfo.high_score;
    currentGameInfoState.score = game->gameInfo.score;
    currentGameInfoState.level = game->gameInfo.level;
    currentGameInfoState.speed = game->gameInfo.speed;
    currentGameInfoState.pause = game->gameInfo.pause;
    currentGameInfoState.next = game->gameInfo.next;
  }
  return currentGameInfoState;
}