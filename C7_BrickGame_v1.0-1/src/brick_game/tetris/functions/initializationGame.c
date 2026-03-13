/**
 * @file initializationGame.c
 * @ingroup InitializationTetrisGame
 * @brief Функции для начальной инициализации игры Tetris
 */

#include "../include/tetris.h"

/**
 * @ingroup InitializationTetrisGame
 * @brief Инициализация игры в тетрис.
 *
 * Функция отвечает за полную инициализацию игры в тетрис.
 * Устанавливает размеры игрового поля, начальное состояние игры и
 * вызывает последовательно функции инициализации других компонентов игры.
 *
 * @param game Указатель на структуру текущего состояния игры.
 * @param settings Настройки инициализации игры.
 * @return Возвращает код завершения инициализации.
 */
int initializationTetrisGame(GameCurrentState *game, InitSettings *settings) {
  if (settings == NULL) {
    return S21_INCORRECT_COMPLETE;
  }
  int code = S21_CORRECT_COMPLETE;

  game->gameField.height = settings->fieldHeight;
  game->gameField.width = settings->fieldWidth;
  game->signalState = START_FSM;
  code = initializationGameField(game);

  if (code == S21_CORRECT_COMPLETE) {
    code = initializationAllFiguresFromDir(&game->allFigurest, settings);
  }

  if (code == S21_CORRECT_COMPLETE) {
    code = initializationGameSettings(game);
  }

  return code;
}

/**
 * @ingroup InitializationTetrisGame
 * @brief Инициализация игрового поля тетриса.
 * Функция инициализирует игровое поле тетриса, выделяя память и устанавливая
 * начальные значения ячеек и игровых данных.
 *
 * @param game Указатель на структуру текущего состояния игры.
 * @return Возвращает код завершения инициализации поля.
 */
int initializationGameField(GameCurrentState *game) {
  if (game == NULL || game->gameField.height <= 0 ||
      game->gameField.width <= 0) {
    return S21_INCORRECT_COMPLETE;
  }
  int code = S21_CORRECT_COMPLETE;

  game->gameField.cells = (Block **)allocate2DArray(
      game->gameField.height, sizeof(Block) * game->gameField.width);
  game->gameInfo.field = (int **)allocate2DArray(
      game->gameField.height, sizeof(int) * game->gameField.width);
  if (game->gameField.cells == NULL || game->gameInfo.field == NULL) {
    code = S21_INCORRECT_COMPLETE;
  }

  return code;
}

/**
 * @ingroup InitializationTetrisGame
 * @brief Инициализация настроек игры.
 *
 * Функция устанавливает основные параметры игры: размеры поля, начальный счет,
 * скорость падения фигур, текущий уровень, наивысший счет и другие важные
 * настройки.
 *
 * @param game Указатель на структуру текущего состояния игры.
 * @return Возвращает код завершения инициализации настроек.
 */
int initializationGameSettings(GameCurrentState *game) {
  if (game == NULL) {
    return S21_INCORRECT_COMPLETE;
  }

  int code = S21_CORRECT_COMPLETE;
  int width = game->gameField.width;
  int height = game->gameField.height;

  free2DArray((void ***)&(game->currentFigure.blocks),
              game->currentFigure.size);
  free2DArray((void ***)&(game->gameInfo.next), game->currentFigure.size);

  // Заполняем поле пустыми символами
  code = fillFieldsEmptySymbols(game->gameField.cells, game->gameInfo.field,
                                width, height);

  // Если успешно заполнены пустые символы
  if (code == S21_CORRECT_COMPLETE) {
    game->gameInfo.score = 0;  // Устанавливаем начальный счет
    game->gameInfo.high_score =
        loadHighScore(SAVE_DATA);  // Загружаем наивысший счет
    game->ticksToDown = game->ticksLeft =
        TICKS_BASE;  // Устанавливаем начальное состояние тиков
    game->gameInfo.speed = 1;  // Устанавливаем начальную скорость игры
    game->gameInfo.level = 1;  // Устанавливаем начальный уровень игры
    game->gameInfo.pause =
        false;  // Устанавливаем начальное состояние паузы игры
    game->stateAction =
        false;  // Устанавливаем начальное состояние действия игры
    game->nextFigureId =
        rand() % game->allFigurest.count;  // Генерируем следующую фигуру
  }

  return code;
}
