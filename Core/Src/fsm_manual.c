/*
 * fsm_manual.c
 *
 *  Created on: 26 thg 11, 2026
 *      Author: NGUYEN TUAN MANH
 *
 */

#include "fsm_manual.h"
#include "fsm_tuning.h"

// Vào chế độ tay: GIỮ NGUYÊN pha mà chế độ tự động đang hiển thị (đèn không nhảy).

static int manual_phase_from_lights(void) {
	LightState l1 = lane1.currentState;
	LightState l2 = lane2.currentState;

	if (l1 == LIGHT_RED   && l2 == LIGHT_GREEN) return RED1_GREEN2_MAN;
	if (l1 == LIGHT_RED   && l2 == LIGHT_AMBER) return RED1_AMBER2_MAN;
	if (l1 == LIGHT_GREEN && l2 == LIGHT_RED)   return GREEN1_RED2_MAN;
	if (l1 == LIGHT_AMBER && l2 == LIGHT_RED)   return AMBER1_RED2_MAN;

	Global_SetTrafficPair(LIGHT_RED, LIGHT_GREEN);
	return RED1_GREEN2_MAN;
}

void fsm_manual_run(){
	switch (FSM_status){
	case INIT_FSM_MANUAL:
		Global_ClearAllButtons(); // lần nhấn MODE vừa rồi không bị tính là NEXT/MODE ở đây
		FSM_status = manual_phase_from_lights();
		break;

	case RED1_GREEN2_MAN:
		if (Global_IsButtonPressed(BTN_NEXT)) {
			Global_SetTrafficPair(LIGHT_RED, LIGHT_AMBER);
			FSM_status = RED1_AMBER2_MAN;
		}
		if (Global_IsButtonPressed(BTN_MODE)) {
			FSM_status = INIT_FSM_TUNING;
		}
		break;

	case RED1_AMBER2_MAN:
		if (Global_IsButtonPressed(BTN_NEXT)) {
			// Tuyến 2 về Đỏ được ghi trước, tuyến 1 lên Xanh sau (Global_SetTrafficPair lo thứ tự)
			Global_SetTrafficPair(LIGHT_GREEN, LIGHT_RED);
			FSM_status = GREEN1_RED2_MAN;
		}
		if (Global_IsButtonPressed(BTN_MODE)) {
			FSM_status = INIT_FSM_TUNING;
		}
		break;

	case GREEN1_RED2_MAN:
		if (Global_IsButtonPressed(BTN_NEXT)) {
			Global_SetTrafficPair(LIGHT_AMBER, LIGHT_RED);
			FSM_status = AMBER1_RED2_MAN;
		}
		if (Global_IsButtonPressed(BTN_MODE)) {
			FSM_status = INIT_FSM_TUNING;
		}
		break;

	case AMBER1_RED2_MAN:
		if (Global_IsButtonPressed(BTN_NEXT)) {
			Global_SetTrafficPair(LIGHT_RED, LIGHT_GREEN);
			FSM_status = RED1_GREEN2_MAN;
		}
		if (Global_IsButtonPressed(BTN_MODE)) {
			FSM_status = INIT_FSM_TUNING;
		}
		break;

	default:
		
		break;
	}
}
