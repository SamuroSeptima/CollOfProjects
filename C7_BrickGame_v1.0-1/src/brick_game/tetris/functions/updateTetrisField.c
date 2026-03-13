/**
 * @file updateTetrisField.c
 * @ingroup GameLogicTetris
 * @brief Функции отвечающие за основную логику игры
 */

#include "../include/tetris.h"

/**
 * @ingroup GameLogicTetris
 * @brief Обновление игрового поля Tetris.
 *
 * Эта функция обновляет игровое поле Tetris, отображая текущую позицию и форму
 * текущей фигуры на поле. Она проверяет каждую клетку поля и определяет,
 * содержит ли она часть текущей фигуры или является пустой. Результат
 * обновления отображается в game->gameInfo.field.
 *
 * @param game Текущее состояние игры Tetris.
 * @return Возвращает сигнал 0 в случае успешного обновления,
 *         1 в случае ошибки.
 */
int updateTetrisField(GameCurrentState *game) {
  if (game == NULL || &game->gameField == NULL ||
      &game->currentFigure == NULL || game->gameField.cells == NULL ||
      game->gameInfo.field == NULL || game->currentFigure.blocks == NULL) {
    return S21_INCORRECT_COMPLETE;
  }

  GameField *field = &game->gameField;
  GameFigure *figure = &game->currentFigure;

  for (int i = 0; i < game->gameField.height; i++) {
    for (int j = 0; j < game->gameField.width; j++) {
      int sym = field->cells[i][j].b;

      if (sym == 0) {
        int x = j - figure->x;
        int y = i - figure->y;

        if (x >= 0 && x < figure->size && y >= 0 && y < figure->size) {
          sym = figure->blocks[y][x].b;
        }
      }

      game->gameInfo.field[i][j] = sym;
    }
  }

  return S21_CORRECT_COMPLETE;
}