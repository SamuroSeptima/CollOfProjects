#include "../include/gui_cli.h"

UserAction_t getPlayerAction() {
  UserAction_t action = None;
  int ch = getch();

  if (ch == KEY_LEFT_ASCII) {
    action = Left;
  } else if (ch == KEY_RIGHT_ASCII) {
    action = Right;
  } else if (ch == KEY_UP_ASCII) {
    action = Up;
  } else if (ch == KEY_DOWN_ASCII) {
    action = Down;
  } else if (ch == KEY_ENTER_ASCII) {
    action = Start;
  } else if (ch == KEY_PAUSE_ASCII || ch == KEY_PAUSE_ASCII - 32) {
    action = Pause;
  } else if (ch == KEY_QUIT_ASCII || ch == KEY_QUIT_ASCII - 32) {
    action = Terminate;
  } else if (ch == KEY_SPACE_ASCII) {
    action = Action;
  } else if (ch == ERR) {
    action = None;
  }

  return action;
}