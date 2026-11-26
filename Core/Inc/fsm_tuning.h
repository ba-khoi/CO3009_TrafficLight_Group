/*
 * fsm_tuning.h
 *
 *  Created on: 26 thg 11, 2026
 *      Author: Lenovo
 */

#ifndef INC_FSM_TUNING_H_
#define INC_FSM_TUNING_H_

#include "SoftwareTimer.h"
#include "TrafficLight.h"
#include "global.h"
#include "main.h"

#define INIT_FSM_TUNING   11

// Đang chỉnh đèn nào (BTN_NEXT xoay vòng Đỏ -> Vàng -> Xanh -> Đỏ)
#define TUNING_RED        12
#define TUNING_AMBER      13
#define TUNING_GREEN      14

// Giới hạn giá trị (giây) - spec.md mục 6.5
#define TUNE_AMBER_MIN  1
#define TUNE_AMBER_MAX  9
#define TUNE_GREEN_MIN  1
#define TUNE_GREEN_MAX  98
#define TUNE_RED_MIN    (TUNE_GREEN_MIN + TUNE_AMBER_MIN)
#define TUNE_RED_MAX    99

void fsm_tuning_run();

// Cho lớp hiển thị đọc bản nháp đang chỉnh và trạng thái lỗi
const TimeLed* fsm_tuning_get_draft(void);
uint8_t fsm_tuning_has_error(void); // 1 = vừa xác nhận giá trị không hợp lệ (hiện 2 s)

#endif /* INC_FSM_TUNING_H_ */
