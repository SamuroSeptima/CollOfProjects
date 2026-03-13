/**
 * @file loadSaveHighScore.c
 * @ingroup GameLogicTetris
 * @brief Функции отвечающие за основную логику игры
 */

#include "../include/tetris.h"

/**
 * @ingroup GameLogicTetris
 * @brief Сохранение рекордного счета в файл.
 *
 * Эта функция сохраняет текущий рекордный счет в указанный файл.
 *
 * @param high_score Рекордный счет для сохранения.
 * @param data Путь к файлу для сохранения рекорда.
 * @return Возвращает сигнал 0 в случае успешного сохранения,
 *         1 в случае ошибки.
 */
int saveHighScore(int high_score, char *data) {
  if (high_score < 0 || data == NULL) {
    return S21_INCORRECT_COMPLETE;
  }
  int code = S21_CORRECT_COMPLETE;
  FILE *file = fopen(data, "w");
  if (file == NULL) {
    code = S21_INCORRECT_COMPLETE;
  }

  if (code == S21_CORRECT_COMPLETE) {
    if (fprintf(file, "%d", high_score) < 0) {
      code = S21_INCORRECT_COMPLETE;
    }
  }

  if (file != NULL) {
    fclose(file);
  }
  return code;
}

/**
 * @ingroup GameLogicTetris
 * @brief Загрузка рекордного счета из файла.
 *
 * Эта функция загружает сохраненный рекордный счет из указанного файла.
 *
 * @param data Путь к файлу, содержащему рекорд.
 * @return Возвращает загруженный рекордный счет или сигнал -1
 *         в случае ошибки.
 */
int loadHighScore(char *data) {
  if (data == NULL) {
    return S21_INCORRECT_FILE_DATA;
  }
  int highScore = 0;
  int code = S21_CORRECT_COMPLETE;
  FILE *file = fopen(data, "r");

  if (file == NULL) {
    code = S21_INCORRECT_COMPLETE;
  }

  if (code == S21_CORRECT_COMPLETE) {
    if (fscanf(file, "%d", &highScore) != 1) {
      highScore = S21_INCORRECT_FILE_DATA;
    }
  }

  if (highScore < 0) {
    highScore = S21_INCORRECT_FILE_DATA;
  }

  if (file != NULL) {
    fclose(file);
  }
  return highScore;
}