/**
 * @file initializationFiguresFromDir.c
 * @ingroup InitializationTetrisFigures
 * @brief Функции для начальной инициализации фигур игры Tetris
 */

#include "../include/tetris.h"

/**
 * @ingroup InitializationTetrisFigures
 * @brief Инициализация всех фигур из указанной директории.
 *
 * Инициализирует структуру GameFiguresType с заданными настройками, а именно
 * выделяет память под блоки фигур, загружает фигуры из директории с заданным
 * форматом.
 *
 * @param figures Указатель на структуру GameFiguresType.
 * @param initSettings Настройки инициализации.
 * @return Возвращает код завершения инициализации.
 */
int initializationAllFiguresFromDir(GameFiguresType *figures,
                                    InitSettings *initSettings) {
  if (figures == NULL || initSettings->dir == NULL ||
      initSettings->count <= 0 || initSettings->figureSize <= 0 ||
      initSettings->format == NULL) {
    return S21_INCORRECT_COMPLETE;
  }

  int code = S21_CORRECT_COMPLETE;
  DIR *directory = NULL;

  figures->count = initSettings->count;
  figures->size = initSettings->figureSize;

  figures->blocks = (Block **)allocate2DArray(
      figures->count, sizeof(Block) * figures->size * figures->size);
  if (figures->blocks == NULL) {
    code = S21_INCORRECT_COMPLETE;
  }

  if (code == S21_CORRECT_COMPLETE) {
    directory = opendir(initSettings->dir);
    if (directory == NULL) {
      code = S21_INCORRECT_COMPLETE;
    }
  }

  if (code == S21_CORRECT_COMPLETE) {
    writingFigureToArray(directory, figures, initSettings->dir,
                         initSettings->format, &code);
    closedir(directory);
  }

  if (code != S21_CORRECT_COMPLETE) {
    free2DArray((void ***)&(figures->blocks), figures->count);
    figures->blocks = NULL;
  }

  return code;
}

/**
 * @ingroup InitializationTetrisFigures
 * @brief Запись фигур из директории в массив фигур.
 *
 * Считывает все файлы из указанной директории, соответствующие заданному
 * формату, и инициализирует каждую фигуру в массиве структуры GameFiguresType.
 *
 * @param directory Указатель на открытую директорию.
 * @param figures Указатель на структуру GameFiguresType.
 * @param dirPath Путь к директории с фигурами.
 * @param format Формат файлов фигур.
 * @param code Указатель на переменную для кода завершения.
 */
void writingFigureToArray(DIR *directory, GameFiguresType *figures,
                          const char *dirPath, const char *format, int *code) {
  if (directory == NULL || figures == NULL || dirPath == NULL ||
      format == NULL) {
    if (code != NULL) {
      *code = S21_INCORRECT_COMPLETE;
    }
    return;
  }
  struct dirent *dirEntry;
  int figureIndex = 0;

  if (code != NULL) {
    while ((dirEntry = readdir(directory)) != NULL &&
           figureIndex < figures->count) {
      if (strstr(dirEntry->d_name, format) != NULL) {
        char filepath[FILENAME_MAX];
        snprintf(filepath, FILENAME_MAX, "%s/%s", dirPath, dirEntry->d_name);
        initializationFiguresFromFile(figures->blocks[figureIndex], filepath,
                                      figures->size, code);

        if (*code != S21_CORRECT_COMPLETE) {
          break;
        }

        figureIndex++;
      }
    }
  }

  if ((code != NULL && *code != S21_CORRECT_COMPLETE) ||
      (figureIndex != figures->count)) {
    *code = S21_INCORRECT_COMPLETE;
  }
}

/**
 * @ingroup InitializationTetrisFigures
 * @brief Инициализация фигуры из файла.
 *
 * Инициализирует одну фигуру из файла по заданному пути.
 *
 * @param block Указатель на массив блоков фигуры.
 * @param filepath Путь к файлу с фигурой.
 * @param size Размер фигуры.
 * @param code Указатель на переменную для кода завершения.
 */
void initializationFiguresFromFile(Block *block, const char *filepath,
                                   const int size, int *code) {
  if (size <= 0 || block == NULL || filepath == NULL) {
    if (code != NULL) {
      *code = S21_INCORRECT_COMPLETE;
    }
    return;
  }

  FILE *file = fopen(filepath, "r");

  if (file == NULL) {
    *code = S21_INCORRECT_COMPLETE;
  }

  if (code != NULL && *code == S21_CORRECT_COMPLETE) {
    for (int i = 0; i < size && *code == S21_CORRECT_COMPLETE; i++) {
      for (int j = 0; j < size && *code == S21_CORRECT_COMPLETE; j++) {
        if (fscanf(file, "%d", &block[i * size + j].b) != 1) {
          *code = S21_INCORRECT_COMPLETE;
        }
      }
    }
  }

  if (file != NULL) {
    fclose(file);
  }
}