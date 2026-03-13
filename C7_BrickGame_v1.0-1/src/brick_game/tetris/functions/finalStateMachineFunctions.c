/**
 * @file finalStateMachineFunctions.c
 * @ingroup FinalStateMachineBehaviour
 * @brief Функции для работы с конечным автоматом игры Тетрис.
 */

#include "../include/tetris.h"

/**
 * @ingroup FinalStateMachineBehaviour
 * @brief Инициализация и запуск начального состояния игры.
 * Устанавливает сигнал состояния в START_FSM и вызывает функцию
 * spawnFinalState, если указатель на игру не равен NULL и состояние сигнала
 * соответствует START_FSM.
 *
 * @param game Указатель на текущее состояние игры.
 * @param game
 */
void startFinalState(GameCurrentState *game) {
  game->signalState = START_FSM;
  if (game != NULL && game->signalState == START_FSM) {
    spawnFinalState(game);
  }
}

/**
 * @ingroup FinalStateMachineBehaviour
 * @brief Инициализация появления новой фигуры в игре.
 *
 * Инициализирует фигуру для появления на игровом поле. Если происходит
 * коллизия, вызывается функция gameOverFinalState. В противном случае
 * обновляется отображение следующей фигуры и вызывается функция moveFinalState.
 *
 * @param game Указатель на текущее состояние игры.
 */
void spawnFinalState(GameCurrentState *game) {
  spawnFigureLogicAndCalculateNext(game);
  if (collisionTetrisFigures(game) == S21_COLLISION) {
    gameOverFinalState(game);
  } else {
    updateNextFigureDisplay(game);
    moveFinalState(game);
    game->stateAction = true;
  }
}

/**
 * @ingroup FinalStateMachineBehaviour
 * @brief Установка состояния движения фигуры.
 *
 * Устанавливает сигнал состояния в MOVING_FSM.
 *
 * @param game Указатель на текущее состояние игры.
 */
void moveFinalState(GameCurrentState *game) {
  if (game != NULL) {
    game->signalState = MOVING_FSM;
  }
}

/**
 * @ingroup FinalStateMachineBehaviour
 * @brief Управление паузой в игре.
 *
 * Если игра на паузе, снимает её и устанавливает состояние MOVING_FSM.
 * В противном случае ставит игру на паузу и устанавливает состояние PAUSE_FSM.
 *
 * @param game Указатель на текущее состояние игры.
 */
void pauseFinalState(GameCurrentState *game) {
  if (game != NULL) {
    if (game->gameInfo.pause) {
      game->signalState = MOVING_FSM;
      game->gameInfo.pause = false;
    } else {
      game->signalState = PAUSE_FSM;
      game->gameInfo.pause = true;
    }
  }
}

/**
 * @ingroup FinalStateMachineBehaviour
 * @brief Завершение игры.
 *
 * Устанавливает сигнал состояния в TERMINATE_FSM.
 *
 * @param game Указатель на текущее состояние игры.
 */
void terminateFinalState(GameCurrentState *game) {
  if (game != NULL) {
    game->signalState = TERMINATE_FSM;
  }
}

/**
 * @ingroup FinalStateMachineBehaviour
 * @brief Движение фигуры влево.
 *
 * Перемещает текущую фигуру влево. Если происходит коллизия, отменяет
 * перемещение.
 *
 * @param game Указатель на текущее состояние игры.
 */
void leftFinalState(GameCurrentState *game) {
  if (game != NULL && game->signalState == MOVING_FSM) {
    game->currentFigure.x--;
    if (collisionTetrisFigures(game) == S21_COLLISION) {
      game->currentFigure.x++;
    }
    moveFinalState(game);
  }
}

/**
 * @ingroup FinalStateMachineBehaviour
 * @brief Движение фигуры вправо.
 *
 * Перемещает текущую фигуру вправо. Если происходит коллизия, отменяет
 * перемещение.
 *
 * @param game Указатель на текущее состояние игры.
 */
void rightFinalState(GameCurrentState *game) {
  if (game != NULL && game->signalState == MOVING_FSM) {
    game->currentFigure.x++;
    if (collisionTetrisFigures(game) == S21_COLLISION) {
      game->currentFigure.x--;
    }
    moveFinalState(game);
  }
}

/**
 * @ingroup FinalStateMachineBehaviour
 * @brief (Не используется) Движение фигуры вверх.
 *
 * Предусмотрена для движений вверх, но не используется.
 *
 * @param game Указатель на текущее состояние игры.
 */
void upFinalState(GameCurrentState *game) {  // не используется по условию
  if (game != NULL && game->signalState == MOVING_FSM) {
    moveFinalState(game);
  }
}

/**
 * @ingroup FinalStateMachineBehaviour
 * @brief Поворот фигуры.
 *
 * Выполняет поворот текущей фигуры и устанавливает состояние MOVING_FSM.
 *
 * @param game Указатель на текущее состояние игры.
 */
void actionFinalState(GameCurrentState *game) {
  if (game != NULL && game->signalState == MOVING_FSM) {
    handleTetFigureRotation(game);
    moveFinalState(game);
  }
}

/**
 * @ingroup FinalStateMachineBehaviour
 * @brief Движение фигуры вниз.
 *
 * Перемещает текущую фигуру вниз. Если происходит коллизия, отменяет
 * перемещение.
 *
 * @param game Указатель на текущее состояние игры.
 */
void downFinalState(GameCurrentState *game) {
  if (game != NULL && game->signalState == MOVING_FSM) {
    game->currentFigure.y++;
    if (collisionTetrisFigures(game) == S21_COLLISION) {
      game->currentFigure.y--;
    }
    moveFinalState(game);
  }
}

/**
 * @ingroup FinalStateMachineBehaviour
 * @brief Перемещение фигуры вниз до столкновения.
 *
 * Перемещает текущую фигуру вниз до столкновения с другими фигурами или
 * границей. Если происходит коллизия, устанавливает состояние SHIFTING_FSM и
 * вызывает функцию connectFinalState.
 *
 * @param game Указатель на текущее состояние игры.
 */
void shiftFinalState(GameCurrentState *game) {
  if (game != NULL && game->signalState == MOVING_FSM) {
    game->currentFigure.y++;
    if (collisionTetrisFigures(game) == S21_COLLISION) {
      game->currentFigure.y--;
      game->signalState = SHIFTING_FSM;
      connectFinalState(game);
    }
  }
}

/**
 * @ingroup FinalStateMachineBehaviour
 * @brief Подтверждение установки фигуры.
 *
 * Устанавливает фигуру на игровом поле, обновляет счет и вызывает
 * spawnFinalState для появления новой фигуры.
 *
 * @param game Указатель на текущее состояние игры.
 */
void connectFinalState(GameCurrentState *game) {
  if (game != NULL && game->signalState == SHIFTING_FSM) {
    game->signalState = CONNECT_FSM;
    plantFigureOnField(game);
    countScoreTetrisGame(game, SAVE_DATA);
    spawnFinalState(game);
  }
}

/**
 * @ingroup FinalStateMachineBehaviour
 * @brief Завершение игры.
 *
 * Устанавливает сигнал состояния в GAMEOVER_FSM и инициализирует настройки
 * игры.
 *
 * @param game Указатель на текущее состояние игры.
 */
void gameOverFinalState(GameCurrentState *game) {
  game->signalState = GAMEOVER_FSM;
  initializationGameSettings(game);
}
