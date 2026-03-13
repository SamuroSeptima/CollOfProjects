#ifndef TETRIS_OBJECTS_H
#define TETRIS_OBJECTS_H

/**
 * @file tetris_objects.h
 * @brief Заголовочный файл, содержащий определения структур данных для игры
 * Tetris.
 */

#define FSM_ACTION 8  // Количество действи
#define FSM_STATES 9  // Количество состояний

#include <stdbool.h>

/**
 * @brief Перечисление действий пользователя в игре Tetris.
 */
typedef enum {
  None,      /**< Нет действия */
  Start,     /**< Начать игру */
  Pause,     /**< Поставить игру на паузу */
  Terminate, /**< Завершить игру */
  Left,      /**< Движение фигуры влево */
  Right,     /**< Движение фигуры вправо */
  Up,    /**< Движение фигуры вверх (не активно) */
  Down,  /**< Ускорение падения фигуры */
  Action /**< Действие (поворот фигуры) */
} UserAction_t;

/**
 * @brief Перечисление состояний конечного автомата игры Tetris.
 */
typedef enum {
  NONE_FSM,     /**< Нет состояния */
  START_FSM,    /**< Начальное состояние */
  PAUSE_FSM,    /**< Состояние паузы */
  SPAWN_FSM,    /**< Состояние спауна фигуры */
  MOVING_FSM,   /**< Состояние движения фигуры */
  SHIFTING_FSM, /**< Состояние сдвига фигуры */
  CONNECT_FSM,  /**< Состояние соединения */
  GAMEOVER_FSM, /**< Состояние завершения игры */
  TERMINATE_FSM /**< Состояние завершения программы */
} FinalStateMachine;

/**
 * @brief Структура, содержащая информацию о текущем состоянии игры Tetris.
 */
typedef struct {
  int **field;    /**< Поле игры */
  int **next;     /**< Следующая фигура */
  int score;      /**< Текущий счёт */
  int high_score; /**< Рекордный счёт */
  int level;      /**< Текущий уровень */
  int speed;      /**< Текущая скорость */
  int pause;      /**< Флаг паузы игры */
} GameInfo_t;

/**
 * @brief Структура, представляющая блок (ячейку) игрового поля Tetris.
 */
typedef struct {
  int b; /**< Содержимое блока */
} Block;

/**
 * @brief Структура, описывающая фигуру в игре Tetris.
 */
typedef struct {
  int x; /**< Координата X верхнего левого угла фигуры */
  int y; /**< Координата Y верхнего левого угла фигуры */
  int size;       /**< Размер фигуры */
  Block **blocks; /**< Двумерный массив блоков, составляющих фигуру */
} GameFigure;

/**
 * @brief Структура, описывающая игровое поле Tetris.
 */
typedef struct {
  int height;    /**< Высота поля */
  int width;     /**< Ширина поля */
  Block **cells; /**< Двумерный массив ячеек поля */
} GameField;

/**
 * @brief Структура, описывающая типы фигур в игре Tetris.
 */
typedef struct {
  int count;      /**< Количество фигур */
  int size;       /**< Размер фигур */
  Block **blocks; /**< Двумерный массив блоков фигур */
} GameFiguresType;

/**
 * @brief Структура, описывающая начальные настройки игры Tetris.
 */
typedef struct {
  int fieldWidth;     /**< Ширина поля */
  int fieldHeight;    /**< Высота поля */
  int figureSize;     /**< Размер фигуры */
  const char *dir;    /**< Директория */
  const char *format; /**< Формат */
  int count;          /**< Количество */
} InitSettings;

/**
 * @brief Структура, описывающая текущее состояние игры Tetris.
 */
typedef struct {
  GameInfo_t gameInfo; /**< Информация о текущем состоянии игры */
  GameField gameField;           /**< Игровое поле */
  GameFigure currentFigure;      /**< Текущая фигура */
  GameFiguresType allFigurest;   /**< Все типы фигур */
  FinalStateMachine signalState; /**< Сигнальное состояние */
  int nextFigureId; /**< Идентификатор следующей фигуры */
  int ticksToDown;  /**< Тики до падения */
  int ticksLeft;    /**< Оставшиеся тики */
  bool stateAction; /**< Действие состояния */
} GameCurrentState;

/**
 * @brief Тип указателя на функцию действия игры Tetris.
 *
 * Тип указателя на функцию, которая принимает указатель на текущее состояние
 * игры Tetris (`GameCurrentState *`) в качестве аргумента и ничего не
 * возвращает.
 */
typedef void (*action)(GameCurrentState *);

#endif