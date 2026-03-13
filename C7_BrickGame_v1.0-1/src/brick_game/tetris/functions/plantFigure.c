/**
 * @file plantFigure.c
 * @ingroup GameLogicTetris
 * @brief Функции отвечающие за основную логику игры
 */

#include "../include/tetris.h"

/**
 * @ingroup GameLogicTetris
 * @brief Размещение текущей фигуры на игровом поле.
 *
 * Эта функция размещает текущую фигуру игры на игровом поле, записывая блоки
 * фигуры в соответствующие ячейки игрового поля.
 *
 * @param game Текущее состояние игры Tetris.
 * @return Возвращает сигнал 0 в случае успешного размещения,
 *         1 в случае ошибки.
 */
int plantFigureOnField(GameCurrentState *game) {
  if (game == NULL || &game->currentFigure == NULL) {
    return S21_INCORRECT_COMPLETE;
  }

  GameFigure *writtenCurrentFigure = &game->currentFigure;
  for (int i = 0; i < writtenCurrentFigure->size; i++) {
    for (int j = 0; j < writtenCurrentFigure->size; j++)
      if (writtenCurrentFigure->blocks[i][j].b != 0) {
        int fx = writtenCurrentFigure->x + j;
        int fy = writtenCurrentFigure->y + i;
        if (fx >= 0 && fx < game->gameField.width && fy >= 0 &&
            fy < game->gameField.height) {
          game->gameField.cells[fy][fx].b =
              writtenCurrentFigure->blocks[i][j].b;
        }
      }
  }
  return S21_CORRECT_COMPLETE;
}
