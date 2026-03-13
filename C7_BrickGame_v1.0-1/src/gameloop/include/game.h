#ifndef GAME_H
#define GAME_H

#include "../../brick_game/tetris/include/tetris.h"
#include "../../general/include/general.h"

#define BASIC_DELAY_NANO_FORMAT 2e7
#define BASIC_DECREMENT_DELAY 1.5e6

void tetrisInitializationSettings(InitSettings *settings,
                                  GameCurrentState *game, GameWindows *windows);
void tetrisInitializationGame(InitSettings *settings, GameCurrentState *game,
                              GameWindows *windows,
                              action ***finalStateMachineMatrix);
void tetrisMainGameLoop(GameCurrentState *game, GameWindows *windows,
                        action ***finalStateMachineMatrix);
void tetrisCleanupGame(GameCurrentState *game, GameWindows *windows,
                       action ***finalStateMachineMatrix);

#endif