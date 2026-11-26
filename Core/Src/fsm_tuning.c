/*
 * fsm_tuning.c
 *
 *  Created on: 26 thg 11, 2026
 *      Author: NGUYEN TUAN MANH
 *
 */

#include "fsm_tuning.h"
#include "fsm_automatic.h"

#define ERROR_SHOW_BLINKS 4 // 4 nhịp nháy x 500 ms = 2 s hiển thị lỗi

static TimeLed draft;           // thời gian đang chỉnh (giây)
static uint8_t blink_on = 0;    // pha nháy hiện tại: 1 = Vàng, 0 = Tắt
static uint8_t error_blinks = 0; // > 0: đang hiển thị lỗi, đếm lùi theo nhịp nháy

const TimeLed* fsm_tuning_get_draft(void) { return &draft; }
uint8_t fsm_tuning_has_error(void)        { return error_blinks > 0; }

// Nháy Vàng cả 2 tuyến mỗi 500 ms.
static void tuning_blink(void) {
	if (isTimerExpired(timer_blink)) {
		blink_on = !blink_on;
		if (blink_on) Global_SetTrafficPair(LIGHT_AMBER, LIGHT_AMBER);
		else          Global_SetTrafficPair(LIGHT_OFF, LIGHT_OFF);
		if (error_blinks > 0) error_blinks--;
		SetTimer(timer_blink);
	}
}

// Tăng/giảm 1 giá trị theo UP/DOWN, kẹp trong [min, max]
static void tuning_adjust(uint32_t *value, uint32_t min, uint32_t max) {
	if (Global_IsButtonPressed(BTN_UP) && *value < max) {
		(*value)++;
	}
	if (Global_IsButtonPressed(BTN_DOWN) && *value > min) {
		(*value)--;
	}
}

// Ràng buộc hợp lệ giữa 3 thời gian
static uint8_t tuning_is_valid(const TimeLed *t) {
	if (t->Yellow < TUNE_AMBER_MIN || t->Yellow > TUNE_AMBER_MAX) return 0;
	if (t->Green  < TUNE_GREEN_MIN || t->Green  > TUNE_GREEN_MAX) return 0;
	if (t->Red    > TUNE_RED_MAX) return 0;
	return t->Red == t->Green + t->Yellow;
}

// Xử lý BTN_MODE chung cho cả 3 trạng thái chỉnh
static void tuning_check_confirm(void) {
	if (Global_IsButtonPressed(BTN_MODE)) {
		if (tuning_is_valid(&draft)) {
			Traffic_SetTime(&lane1, draft);
			Traffic_SetTime(&lane2, draft);
			error_blinks = 0;
			FSM_status = INIT_FSM_AUTOMATIC; 
		} else {
			error_blinks = ERROR_SHOW_BLINKS;
		}
	}
}

void fsm_tuning_run(){
	switch (FSM_status){
	case INIT_FSM_TUNING:
		draft = lane1.time;                  
		error_blinks = 0;
		blink_on = 1;
		Global_SetTrafficPair(LIGHT_AMBER, LIGHT_AMBER); 
		SetTimer_With_duration(timer_blink, 500);
		Global_ClearAllButtons();
		FSM_status = TUNING_RED;
		break;

	case TUNING_RED:
		tuning_blink();
		tuning_adjust(&draft.Red, TUNE_RED_MIN, TUNE_RED_MAX);
		if (Global_IsButtonPressed(BTN_NEXT)) {
			FSM_status = TUNING_AMBER;
		}
		tuning_check_confirm();
		break;

	case TUNING_AMBER:
		tuning_blink();
		tuning_adjust(&draft.Yellow, TUNE_AMBER_MIN, TUNE_AMBER_MAX);
		if (Global_IsButtonPressed(BTN_NEXT)) {
			FSM_status = TUNING_GREEN;
		}
		tuning_check_confirm();
		break;

	case TUNING_GREEN:
		tuning_blink();
		tuning_adjust(&draft.Green, TUNE_GREEN_MIN, TUNE_GREEN_MAX);
		if (Global_IsButtonPressed(BTN_NEXT)) {
			FSM_status = TUNING_RED;
		}
		tuning_check_confirm();
		break;

	default:
		
		break;
	}
}
