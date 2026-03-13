#ifndef TETRIS_FREE_MEMORY_H
#define TETRIS_FREE_MEMORY_H

/**
 * @file tetris_memory.h
 * @brief Заголовочный файл, содержащий функции отвечающие за выделение памяти и
 * освобождение.
 */

#include <stdio.h>

#include "tetris_objects.h"

/**
 * @defgroup AllocatingСlearingMemoryForMainGame
 * @brief Функции для выделения и освобождения памяти в основной игре тетрис.
 *
 * Эти функции обеспечивают выделение и освобождение памяти для различных
 * структур данных, используемых в основной игре тетрис, таких как фигуры,
 * игровое поле и информация о состоянии игры.
 */
int freeMemoryTetrisGame(GameCurrentState *game);

int freeMemoryCLIGameInfo(GameCurrentState *game);

void free2DArray(void ***array, int rows);

void **allocate2DArray(int size, size_t elementSize);

#endif