#ifndef TETRIS_FSM_H
#define TETRIS_FSM_H

#include "tetris_objects.h"

/**
 * @file tetris_fsm.h
 * @brief Заголовочный файл, отвечающий за конечные автоматы (FSM).
 */

/**
 * @defgroup FinalStateMachineContainer
 * @brief Функции для создания, получения и очищения матрицы конечных автоматов,
 * содержащих логику игры.
 *
 * Эти функции включают создание матрицы действий конечных автоматов, получение
 * действий из матрицы на основе текущего состояния и пользовательского ввода, а
 * также освобождение памяти, используемой матрицей.
 *
 */
action **createFinalStateMachineMatrix();
action getFinalStateMachineAction(action **finalStateMachineMatrix,
                                  FinalStateMachine state,
                                  UserAction_t userAction);
int freeFinalStateMachineMatrix(action ***finalStateMachineMatrix);

/**
 * @defgroup FinalStateMachineBehaviour
 * @brief Функции, управляющие состоянием игры в текущий момент времени
 * (механика конечного автомата). Эти функции обрабатывают действия, вызванные
 * пользователем или происходящие автоматически в игре, такие как перемещение
 * фигуры, пауза и завершение игры.
 *
 */
void startFinalState(GameCurrentState *game);
void spawnFinalState(GameCurrentState *game);
void moveFinalState(GameCurrentState *game);
void pauseFinalState(GameCurrentState *game);
void terminateFinalState(GameCurrentState *game);
void upFinalState(GameCurrentState *game);
void rightFinalState(GameCurrentState *game);
void leftFinalState(GameCurrentState *game);
void downFinalState(GameCurrentState *game);
void actionFinalState(GameCurrentState *game);
void shiftFinalState(GameCurrentState *game);
void connectFinalState(GameCurrentState *game);
void gameOverFinalState(GameCurrentState *game);

#endif