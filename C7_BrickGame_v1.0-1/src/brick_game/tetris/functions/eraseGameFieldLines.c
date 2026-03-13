/**
 * @file eraseGameFieldLines.c
 * @ingroup GameLogicTetris
 * @brief Функции отвечающие за основную логику игры
 */

#include "../include/tetris.h"

/**
 * @ingroup GameLogicTetris
 * @brief Удаление заполненных линий на игровом поле.
 *
 * Эта функция проверяет все строки игрового поля на наличие заполненных линий.
 * Если линия полностью заполнена, она удаляется, а все линии выше сдвигаются
 * вниз.
 *
 * @param game Указатель на текущее состояние игры.
 * @return Возвращает количество удаленных линий.
 */
int eraseGameFieldLines(GameCurrentState *game) {
  if (game == NULL || &game->gameField == NULL) {
    return 0;
  }

  int count = 0;
  GameField *field = &game->gameField;

  for (int i = field->height - 1; i >= 0; i--) {
    while (lineFilled(i, field)) {
      dropLine(i, field);
      count++;
    }
  }

  return count;
}

/**
 * @ingroup GameLogicTetris
 * @brief Проверка заполненности строки на игровом поле.
 *
 * Эта функция проверяет, заполнена ли строка игрового поля.
 *
 * @param row Индекс строки для проверки.
 * @param field Указатель на структуру игрового поля.
 * @return Возвращает 1, если строка заполнена, иначе 0.
 */
int lineFilled(int row, GameField *field) {
  int isFullField = 1;
  for (int j = 0; isFullField && j < field->width; j++) {
    if (field->cells[row][j].b == 0) {
      isFullField = 0;
    }
  }
  return isFullField;
}

/**
 * @ingroup GameLogicTetris
 * @brief Сдвиг строк вниз после удаления заполненной строки.
 *
 * Эта функция сдвигает все строки выше указанной вниз на одну позицию.
 * Верхняя строка заполняется пустыми блоками.
 *
 * @param row Индекс строки, которая была удалена.
 * @param field Указатель на структуру игрового поля.
 */
void dropLine(int row, GameField *field) {
  for (int k = row; k > 0; k--) {
    for (int j = 0; j < field->width; j++) {
      field->cells[k][j].b = field->cells[k - 1][j].b;
    }
  }

  for (int j = 0; j < field->width; j++) {
    field->cells[0][j].b = 0;
  }
}