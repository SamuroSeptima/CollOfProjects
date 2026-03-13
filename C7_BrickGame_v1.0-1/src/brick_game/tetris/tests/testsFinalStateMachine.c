#include "tetris_tests.h"

START_TEST(testCreateFinalStateMachineMatrix) {
  action **fsmMatrix = createFinalStateMachineMatrix();
  ck_assert_ptr_nonnull(fsmMatrix);

  for (int i = 0; i < FSM_ACTION; i++) {
    ck_assert_ptr_nonnull(fsmMatrix[i]);
  }

  int code = freeFinalStateMachineMatrix(&fsmMatrix);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
}
END_TEST

START_TEST(testGetFinalStateMachineActionValid) {
  action **fsmMatrix = createFinalStateMachineMatrix();
  ck_assert_ptr_nonnull(fsmMatrix);

  action act = getFinalStateMachineAction(fsmMatrix, START_FSM, Start);
  ck_assert_ptr_eq(act, startFinalState);

  act = getFinalStateMachineAction(fsmMatrix, MOVING_FSM, Left);
  ck_assert_ptr_eq(act, leftFinalState);

  act = getFinalStateMachineAction(fsmMatrix, GAMEOVER_FSM, Start);
  ck_assert_ptr_eq(act, startFinalState);

  int code = freeFinalStateMachineMatrix(&fsmMatrix);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
}
END_TEST

START_TEST(testGetFinalStateMachineActionInvalid) {
  action **fsmMatrix = createFinalStateMachineMatrix();
  ck_assert_ptr_nonnull(fsmMatrix);

  action act = getFinalStateMachineAction(fsmMatrix, -1, Start);
  ck_assert_ptr_null(act);

  act = getFinalStateMachineAction(fsmMatrix, FSM_ACTION, Start);
  ck_assert_ptr_null(act);

  act = getFinalStateMachineAction(fsmMatrix, START_FSM, -1);
  ck_assert_ptr_null(act);

  act = getFinalStateMachineAction(fsmMatrix, START_FSM, FSM_STATES);
  ck_assert_ptr_null(act);

  int code = freeFinalStateMachineMatrix(&fsmMatrix);
  ck_assert_int_eq(code, TEST_CHECK_CORRECT);
}
END_TEST

START_TEST(testFreeFinalStateMachineMatrix) {
  action **fsmMatrix = createFinalStateMachineMatrix();
  ck_assert_ptr_nonnull(fsmMatrix);

  int code = freeFinalStateMachineMatrix(&fsmMatrix);
  ck_assert_int_eq(code, S21_CORRECT_COMPLETE);
  ck_assert_ptr_null(fsmMatrix);

  code = freeFinalStateMachineMatrix(&fsmMatrix);
  ck_assert_int_eq(code, S21_INCORRECT_COMPLETE);
}
END_TEST

Suite *suiteFinalStateMachine() {
  Suite *suite = suite_create("suite final state machine");

  TCase *tcaseCreateFree = tcase_create("Create and Free FSM Matrix");
  tcase_add_test(tcaseCreateFree, testCreateFinalStateMachineMatrix);
  tcase_add_test(tcaseCreateFree, testFreeFinalStateMachineMatrix);
  suite_add_tcase(suite, tcaseCreateFree);

  TCase *tcaseGetAction = tcase_create("Get FSM Action");
  tcase_add_test(tcaseGetAction, testGetFinalStateMachineActionValid);
  tcase_add_test(tcaseGetAction, testGetFinalStateMachineActionInvalid);
  suite_add_tcase(suite, tcaseGetAction);

  return suite;
}