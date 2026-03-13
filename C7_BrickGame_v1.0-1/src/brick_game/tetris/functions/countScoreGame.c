/**
 * @file countScoreGame.c
 * @ingroup GameLogicTetris
 * @brief Функции отвечающие за основную логику игры
 */

#include "../include/tetris.h"

/**
 * @ingroup GameLogicTetris
 * @brief Подсчет очков в игре Тетрис.
 *
 * Эта функция подсчитывает очки, основываясь на количестве стертых линий.
 * Она обновляет счет и уровень игрока, а также сохраняет новый рекорд, если он
 * был побит.
 *
 * @param game Указатель на текущее состояние игры.
 * @param data Путь к файлу для сохранения рекорда.
 * @return Возвращает сигнал 0 в случае успешного подсчета очков.
 */
int countScoreTetrisGame(GameCurrentState *game, char *data) {
  if (game == NULL || &game->gameInfo == NULL || game->gameInfo.score < 0 ||
      data == NULL) {
    return S21_INCORRECT_COMPLETE;
  }
  int erasedLines = eraseGameFieldLines(game);

  if (erasedLines == ONE_LINE) {
    game->gameInfo.score += ONE_LINE_SCORE;
  } else if (erasedLines == TWO_LINE) {
    game->gameInfo.score += TWO_LINE_SCORE;
  } else if (erasedLines == THREE_LINE) {
    game->gameInfo.score += THREE_LINE_SCORE;
  } else if (erasedLines == FOUR_LINE) {
    game->gameInfo.score += FOUR_LINE_SCORE;
  }

  if (game->gameInfo.score > game->gameInfo.high_score) {
    game->gameInfo.high_score = game->gameInfo.score;
    saveHighScore(game->gameInfo.high_score, data);
  }

  int new_level = game->gameInfo.score / NEXT_LEVEL + NEW_LEVEL;
  if (new_level > game->gameInfo.level && new_level <= MAX_LEVELS) {
    game->gameInfo.level = new_level;
    game->gameInfo.speed = new_level;
  }
  return S21_CORRECT_COMPLETE;
}