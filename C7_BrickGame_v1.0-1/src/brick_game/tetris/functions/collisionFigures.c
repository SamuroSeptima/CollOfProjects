/**
 * @file collisionFigures.c
 * @ingroup GameLogicTetris
 * @brief Функции отвечающие за основную логику игры
 */

#include "../include/tetris.h"

/**
 * @ingroup GameLogicTetris
 * @brief Проверка столкновения текущей фигуры с другими фигурами или границами
 * игрового поля.
 *
 * Эта функция проверяет, сталкивается ли текущая фигура с другими фигурами или
 * границами игрового поля. Если происходит столкновение, возвращает код ошибки
 * S21_COLLISION.
 *
 * @param game Указатель на текущее состояние игры.
 * @return Возвращает сигнал 0, если столкновения нет, или 2, если есть
 * столкновение.
 */
int collisionTetrisFigures(GameCurrentState *game) {
  if (game == NULL || &game->currentFigure == NULL ||
      &game->gameField == NULL) {
    return S21_INCORRECT_COMPLETE;
  }
  int code = S21_CORRECT_COMPLETE;

  GameFigure *figure = &game->currentFigure;
  GameField *field = &game->gameField;

  for (int i = 0; code != S21_COLLISION && i < figure->size; i++) {
    for (int j = 0; code != S21_COLLISION && j < figure->size; j++) {
      if (figure->blocks[i][j].b != 0) {
        int fx = figure->x + j;
        int fy = figure->y + i;

        if (fx < 0 || fx >= field->width || fy < 0 || fy >= field->height) {
          code = S21_COLLISION;
        }

        if (code != S21_COLLISION && field->cells[fy][fx].b != 0) {
          code = S21_COLLISION;
        }
      }
    }
  }

  return code;
}