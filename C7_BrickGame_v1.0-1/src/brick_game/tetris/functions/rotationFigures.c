/**
 * @file rotationFigures.c
 * @ingroup GameLogicTetris
 * @brief Функции отвечающие за основную логику игры
 */

#include "../include/tetris.h"

/**
 * @ingroup GameLogicTetris
 * @brief Поворот текущей фигуры Tetris.
 *
 * Эта функция осуществляет поворот текущей фигуры игры Tetris по часовой
 * стрелке на 90 градусов. Создается новая фигура, которая является повернутой
 * версией текущей фигуры.
 *
 * @param game Текущее состояние игры Tetris.
 * @return Возвращает указатель на новую фигуру, представляющую повернутую
 *         версию текущей фигуры. В случае ошибки возвращает NULL.
 */
GameFigure *rotationTetFigure(GameCurrentState *game) {
  if (game == NULL || &game->currentFigure == NULL) {
    return NULL;
  }
  GameFigure *figure = malloc(sizeof(GameFigure));
  GameFigure *oldGameFigure = &game->currentFigure;

  int size = game->allFigurest.size;

  if (figure != NULL) {
    createTetrisFigure(figure, size);
  }

  if (oldGameFigure != NULL) {
    figure->x = oldGameFigure->x;
    figure->y = oldGameFigure->y;
  }

  if (figure != NULL) {
    for (int i = 0; i < size; i++) {
      for (int j = 0; j < size; j++) {
        figure->blocks[i][j] = oldGameFigure->blocks[size - 1 - j][i];
      }
    }
  }
  return figure;
}

/**
 * @ingroup GameLogicTetris
 * @brief Обработка поворота текущей фигуры Tetris.
 *
 * Эта функция обрабатывает поворот текущей фигуры игры Tetris. Если поворот
 * возможен без столкновений с другими объектами на поле, текущая фигура
 * заменяется на новую повернутую фигуру. В противном случае сохраняется
 * текущее состояние фигуры.
 *
 * @param game Текущее состояние игры Tetris.
 * @return Возвращает сигнал 0 в случае успешного поворота,
 *         1 в случае ошибки.
 */
int handleTetFigureRotation(GameCurrentState *game) {
  if (game == NULL) {
    return S21_INCORRECT_COMPLETE;
  }

  int code = S21_CORRECT_COMPLETE;
  GameFigure *newFigure = rotationTetFigure(game);

  if (newFigure == NULL) {
    code = S21_INCORRECT_COMPLETE;
  }

  if (code == S21_CORRECT_COMPLETE) {
    GameFigure *oldFigure = &game->currentFigure;

    GameFigure tempFigure = *oldFigure;
    game->currentFigure = *newFigure;
    if (collisionTetrisFigures(game) == S21_COLLISION) {
      game->currentFigure = tempFigure;
      free2DArray((void ***)&(newFigure->blocks), newFigure->size);
      free(newFigure);
    } else {
      free2DArray((void ***)&(tempFigure.blocks), tempFigure.size);
      free(newFigure);
    }
  }
  return code;
}
