#include "../include/tetris.h"

/**
 * @ingroup AllocatingСlearingMemoryForMainGame
 * @brief Освобождает память, выделенную для структур данных игрового состояния
 * тетрис.
 *
 * Освобождает память, выделенную под блоки текущей фигуры, ячейки игрового поля
 * и блоки всех фигур. Вызывает функцию освобождения памяти для информации о
 * текущем состоянии игры.
 *
 * @param game Указатель на текущее состояние игры.
 * @return Возвращает сигнал 0 при успешном выполнении и 1 в случае ошибки.
 */
int freeMemoryTetrisGame(GameCurrentState *game) {
  if (game == NULL) {
    return S21_INCORRECT_COMPLETE;
  }

  int code = S21_CORRECT_COMPLETE;

  if (game->currentFigure.blocks != NULL) {
    free2DArray((void ***)&(game->currentFigure.blocks),
                game->currentFigure.size);
  }

  if (game->gameField.cells != NULL) {
    free2DArray((void ***)&(game->gameField.cells), game->gameField.height);
  }

  if (game->allFigurest.blocks != NULL) {
    free2DArray((void ***)&(game->allFigurest.blocks), game->allFigurest.count);
  }

  code = freeMemoryCLIGameInfo(game);

  return code;
}

/**
 * @ingroup AllocatingСlearingMemoryForMainGame
 * @brief Освобождает память, выделенную для информации о текущем состоянии игры
 * тетрис.
 *
 * Освобождает память, выделенную под массивы следующей фигуры и поля игры.
 *
 * @param game Указатель на текущее состояние игры.
 * @return Возвращает S21_CORRECT_COMPLETE при успешном выполнении и
 * S21_INCORRECT_COMPLETE в случае ошибки.
 */
int freeMemoryCLIGameInfo(GameCurrentState *game) {
  if (game == NULL) {
    return S21_INCORRECT_COMPLETE;
  }

  if (game->gameInfo.next != NULL) {
    free2DArray((void ***)&(game->gameInfo.next), game->allFigurest.size);
  }

  if (game->gameInfo.field != NULL) {
    free2DArray((void ***)&(game->gameInfo.field), game->gameField.height);
  }

  return S21_CORRECT_COMPLETE;
}

/**
 * @ingroup AllocatingСlearingMemoryForMainGame
 * @brief Выделяет двумерный массив указателей заданного размера и элементного
 * размера.
 *
 * Выделяет память под двумерный массив указателей заданного размера и выделяет
 * память под каждый элемент массива указателей.
 *
 * @param size Количество строк (размер массива указателей).
 * @param elementSize Размер каждого элемента массива указателей.
 * @return Возвращает указатель на выделенный двумерный массив указателей или
 * NULL в случае ошибки.
 */
void **allocate2DArray(int size, size_t elementSize) {
  if (size <= 0 || elementSize <= 0) {
    return NULL;
  }
  void **array = (void **)malloc(size * sizeof(void *));

  if (array != NULL) {
    for (int i = 0; i < size; i++) {
      array[i] = malloc(elementSize);
      if (array[i] == NULL) {
        for (int j = 0; j < i; j++) {
          free(array[j]);
        }
        free(array);
        array = NULL;
        break;
      }
    }
  }

  return array;
}

/**
 * @ingroup AllocatingСlearingMemoryForMainGame
 * @brief Освобождает память, выделенную под двумерный массив.
 *
 * Освобождает память, выделенную под каждый элемент двумерного массива и под
 * сам массив.
 *
 * @param array Указатель на указатель на двумерный массив.
 * @param rows Количество строк в двумерном массиве.
 */
void free2DArray(void ***array, int rows) {
  if (*array != NULL) {
    for (int i = 0; i < rows; i++) {
      if ((*array)[i] != NULL) {
        free((*array)[i]);
        (*array)[i] = NULL;
      }
    }
    free(*array);
    *array = NULL;
  }
}
