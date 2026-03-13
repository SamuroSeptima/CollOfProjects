#ifndef TETRIS_INIT_H
#define TETRIS_INIT_H

/**
 * @file tetris_init_create.h
 * @brief Заголовочный файл, содержащий функции отвечающие за инициализацию и
 * создание.
 */

#include <dirent.h>

#include "tetris_objects.h"

/**
 * @defgroup InitializationTetrisGame
 * @brief Функции инициализации игры в тетрис.
 *
 * Эти функции отвечают за начальную инициализацию структуры GameCurrentState,
 * выделение памяти и получение настроек из InitSettings
 */
int initializationTetrisGame(GameCurrentState *game, InitSettings *settings);
int initializationGameField(GameCurrentState *game);
int initializationGameSettings(GameCurrentState *game);

/**
 * @defgroup InitializationTetrisFigures
 * @brief Функции инициализации фигур в игру тетрис через файловую систему.
 *
 * Эти функции отвечают за начальную инициализацию структуры GameFiguresType,
 * выделение памяти и заполнение их заданными шаблонами.
 */
int initializationAllFiguresFromDir(GameFiguresType *figures,
                                    InitSettings *initSettings);
void writingFigureToArray(DIR *directory, GameFiguresType *figures,
                          const char *dirPath, const char *format, int *code);
void initializationFiguresFromFile(Block *block, const char *filepath,
                                   const int size, int *code);

/**
 * @defgroup CreatingShapesDuringGame
 * @brief Функции для создания и управления фигурами во время игры в тетрис.
 *
 * Эти функции отвечают за создание новых фигур, их инициализацию и отображение
 * следующей фигуры.
 */
int createTetrisFigure(GameFigure *figure, int size);
int spawnFigureLogicAndCalculateNext(GameCurrentState *game);
int updateNextFigureDisplay(GameCurrentState *game);

/**
 * @defgroup FillStructEmptySymbols
 * @brief Функции отвечающие за начальное заполнение поля и фигур пустыми
 * символами.
 *
 * Пустым символом по определению игры считается 0.
 */
int fillFieldsEmptySymbols(Block **blocks, int **arrayField, int width,
                           int height);

#endif