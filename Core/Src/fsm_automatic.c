/*
 * fsm_automatic.c
 *
 *  Created on: 26 thg 11, 2026
 *      Author: NGUYEN TUAN MANH
 *
 */

#include "fsm_automatic.h"
#include "fsm_manual.h"

// Bắt đầu một pha mới kéo dài 'seconds' giây.
// timer_traffic: báo hết pha.  timer_1s: nhịp đếm ngược hiển thị LCD.
// Nạp lại cả 2 cùng lúc để nhịp 1 s luôn khớp với ranh giới pha.
static void auto_start_phase(uint32_t seconds) {
	SetTimer_With_duration(timer_traffic, seconds * 1000); // SoftwareTimer dùng đơn vị ms
	SetTimer_With_duration(timer_1s, 1000);
}

// Mỗi 1 s giảm bộ đếm ngược của 2 tuyến (giá trị này để LCD hiển thị).
static void auto_update_countdown(void) {
	if (isTimerExpired(timer_1s)) {
		Traffic_UpdateCounter(&lane1);
		Traffic_UpdateCounter(&lane2);
		SetTimer(timer_1s); 
	}
}

void fsm_automatic_run(){
	switch (FSM_status){
	case INIT_FSM_AUTOMATIC:
		// Dọn giao lộ: cả 2 tuyến Đỏ trước, sau đó mới cho tuyến 2 Xanh
		Global_SetTrafficPair(LIGHT_RED, LIGHT_RED);
		Traffic_ChangeState(&lane1, LIGHT_RED);       // nạp lại bộ đếm Đỏ của tuyến 1 từ đầu
		Global_SetTrafficPair(LIGHT_RED, LIGHT_GREEN);

		Global_ClearAllButtons();                     // bỏ các lần nhấn từ chế độ trước
		FSM_status = RED1_GREEN2;
		auto_start_phase(Traffic_GetTimeByState(&lane2, LIGHT_GREEN));
		break;

	case RED1_GREEN2:
		auto_update_countdown();
		if (isTimerExpired(timer_traffic)) {
			Global_SetTrafficPair(LIGHT_RED, LIGHT_AMBER);
			FSM_status = RED1_AMBER2;
			auto_start_phase(Traffic_GetTimeByState(&lane2, LIGHT_AMBER));
		}
		if (Global_IsButtonPressed(BTN_MODE)) {
			FSM_status = INIT_FSM_MANUAL;
		}
		break;

	case RED1_AMBER2:
		auto_update_countdown();
		if (isTimerExpired(timer_traffic)) {
			// Tuyến 2 về Đỏ được ghi trước, tuyến 1 lên Xanh sau
			Global_SetTrafficPair(LIGHT_GREEN, LIGHT_RED);
			FSM_status = GREEN1_RED2;
			auto_start_phase(Traffic_GetTimeByState(&lane1, LIGHT_GREEN));
		}
		if (Global_IsButtonPressed(BTN_MODE)) {
			FSM_status = INIT_FSM_MANUAL;
		}
		break;

	case GREEN1_RED2:
		auto_update_countdown();
		if (isTimerExpired(timer_traffic)) {
			Global_SetTrafficPair(LIGHT_AMBER, LIGHT_RED);
			FSM_status = AMBER1_RED2;
			auto_start_phase(Traffic_GetTimeByState(&lane1, LIGHT_AMBER));
		}
		if (Global_IsButtonPressed(BTN_MODE)) {
			FSM_status = INIT_FSM_MANUAL;
		}
		break;

	case AMBER1_RED2:
		auto_update_countdown();
		if (isTimerExpired(timer_traffic)) {
			Global_SetTrafficPair(LIGHT_RED, LIGHT_GREEN);
			FSM_status = RED1_GREEN2;
			auto_start_phase(Traffic_GetTimeByState(&lane2, LIGHT_GREEN));
		}
		if (Global_IsButtonPressed(BTN_MODE)) {
			FSM_status = INIT_FSM_MANUAL;
		}
		break;

	default:
		
		break;
	}
}
