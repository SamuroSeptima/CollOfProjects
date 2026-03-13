#ifndef TETRIS_GAME_H
#define TETRIS_GAME_H

#include "tetris_objects.h"

/**
 * @file tetris_game.h
 * @brief Заголовочный файл, отвечающий за логику игры.
 */

/**
 *
 * @defgroup GameLogicTetris
 * @brief Логика и обработка игрового процесса в Тетрисе.
 *
 * Эта группа содержит функции, которые управляют основной логикой игры Тетрис,
 * включая проверку столкновений, обновление игрового поля, обработку
 * пользовательских действий, сохранение и загрузку рекордов, вращение фигур и
 * подсчет очков.
 */
int collisionTetrisFigures(GameCurrentState *game);
int updateTetrisField(GameCurrentState *game);
GameInfo_t updateCurrentState(GameCurrentState *game);
int loadHighScore(char *data);
int saveHighScore(int high_score, char *data);
int userInput(GameCurrentState *game, UserAction_t userAction,
              action **finalStateMachineMatrix, bool hold);
int handleTetFigureRotation(GameCurrentState *game);
GameFigure *rotationTetFigure(GameCurrentState *game);
int plantFigureOnField(GameCurrentState *game);
int countScoreTetrisGame(GameCurrentState *game, char *data);
void dropLine(int row, GameField *field);
int lineFilled(int row, GameField *field);
int eraseGameFieldLines(GameCurrentState *game);

#endif
