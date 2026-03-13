/**
 * @file createFigures.c
 * @ingroup CreatingShapesDuringGame
 * @brief Функции отвечающие за создание фигур во время игры
 */

#include "../include/tetris.h"

/**
 * @ingroup CreatingShapesDuringGame
 * @brief Создает тетрисную фигуру заданного размера и инициализирует её.
 *
 * Выделяет память под блоки фигуры, инициализирует их значением 0 и
 * устанавливает начальные координаты и размеры фигуры.
 *
 * @param figure Указатель на структуру GameFigure, в которую будет сохранена
 * созданная фигура.
 * @param size Размер фигуры (ширина и высота).
 * @return Возвращает сигнал 0 при успешном выполнении и 1 в случае ошибки.
 */
int createTetrisFigure(GameFigure *figure, int size) {
  if (size <= 0) {
    return S21_INCORRECT_COMPLETE;
  }

  int code = S21_CORRECT_COMPLETE;
  figure->blocks = (Block **)allocate2DArray(size, sizeof(Block) * size);

  if (figure->blocks == NULL) {
    code = S21_INCORRECT_COMPLETE;
  }

  if (code == S21_CORRECT_COMPLETE) {
    for (int i = 0; i < size; i++) {
      for (int j = 0; j < size; j++) {
        figure->blocks[i][j].b = 0;
      }
    }
  }

  if (code == S21_CORRECT_COMPLETE) {
    figure->x = 0;
    figure->y = 0;
    figure->size = size;
  }

  return code;
}

/**
 * @ingroup CreatingShapesDuringGame
 * @brief Логика создания новой тетрисной фигуры и вычисление следующей фигуры.
 *
 * Инициализирует текущую фигуру в игровом состоянии game, освобождая предыдущую
 * фигуру, и вычисляет следующую фигуру для отображения.
 *
 * @param game Указатель на текущее состояние игры.
 * @return Возвращает сигнал 0 при успешном выполнении и 1 в случае ошибки.
 */
int spawnFigureLogicAndCalculateNext(GameCurrentState *game) {
  if (game == NULL) {
    return S21_INCORRECT_COMPLETE;
  }
  int code = S21_CORRECT_COMPLETE;
  game->signalState = SPAWN_FSM;

  GameFigure *figure = &game->currentFigure;

  if (figure->blocks != NULL) {
    free2DArray((void ***)&(figure->blocks), figure->size);
  }
  code = createTetrisFigure(figure, game->allFigurest.size);

  if (code == S21_CORRECT_COMPLETE) {
    figure->x = game->gameField.width / 2 - figure->size / 2;
    figure->y = 0;
    int fnum = game->nextFigureId;

    for (int i = 0; i < figure->size; i++) {
      for (int j = 0; j < figure->size; j++) {
        figure->blocks[i][j].b =
            game->allFigurest.blocks[fnum][i * figure->size + j].b;
      }
    }
    fnum = rand() % game->allFigurest.count;
    game->nextFigureId = fnum;
  }

  return code;
}

/**
 * @ingroup CreatingShapesDuringGame
 * @brief Обновляет отображение следующей фигуры для игры.
 *
 * Освобождает предыдущее отображение следующей фигуры и обновляет его на основе
 * случайно выбранной фигуры из набора всех фигур игры.
 *
 * @param game Указатель на текущее состояние игры.
 * @return Возвращает сигнал 0 при успешном выполнении и 1 в случае ошибки.
 */
int updateNextFigureDisplay(GameCurrentState *game) {
  if (game == NULL) {
    return S21_INCORRECT_COMPLETE;
  }
  int code = S21_CORRECT_COMPLETE;
  int fnum = game->nextFigureId;
  int **nextFigure = game->gameInfo.next;

  if (nextFigure != NULL) {
    free2DArray((void ***)&(nextFigure), game->allFigurest.size);
  }

  nextFigure = (int **)allocate2DArray(game->allFigurest.size,
                                       sizeof(int) * game->allFigurest.size);

  if (nextFigure != NULL) {
    for (int i = 0; i < game->allFigurest.size; i++) {
      for (int j = 0; j < game->allFigurest.size; j++) {
        nextFigure[i][j] =
            game->allFigurest.blocks[fnum][i * game->allFigurest.size + j].b;
      }
    }
  } else {
    code = S21_INCORRECT_COMPLETE;
  }

  if (code == S21_CORRECT_COMPLETE) {
    game->gameInfo.next = nextFigure;
  }

  return code;
}