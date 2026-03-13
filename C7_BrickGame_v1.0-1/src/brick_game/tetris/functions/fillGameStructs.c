/**
 * @file fillGameStructs.c
 * @ingroup FillStructEmptySymbols
 * @brief Функции для заполнения структуры GameCurrentState 0
 */

#include "../include/tetris.h"

/**
 * @ingroup FillStructEmptySymbols
 * @brief Заполняет переданные блоки и массив игрового поля пустыми символами.
 *
 * Каждый элемент в переданных блоках и массиве игрового поля инициализируется
 * значением 0, представляющим пустой символ в игре.
 *
 * @param blocks Двумерный массив блоков для заполнения.
 * @param arrayField Двумерный массив игрового поля для заполнения.
 * @param width Ширина игрового поля.
 * @param height Высота игрового поля.
 * @return Возвращает сигнал 0 при успешном выполнении и 1 в случае ошибки.
 */
int fillFieldsEmptySymbols(Block **blocks, int **arrayField, int width,
                           int height) {
  if (blocks == NULL || arrayField == NULL || height <= 0 || width <= 0) {
    return S21_INCORRECT_COMPLETE;
  }

  for (int i = 0; i < height; i++) {
    Block *rowBlock = blocks[i];
    int *rowField = arrayField[i];
    for (int j = 0; j < width; j++) {
      rowBlock[j].b = 0;
      rowField[j] = 0;
    }
  }

  return S21_CORRECT_COMPLETE;
}