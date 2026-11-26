/*
 * global.h
 *
 *  Created on: Nov 22, 2026
 *      Author: Duy Khanh
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"
#include "SoftwareTimer.h"
#include "button.h"
#include "TrafficLight.h"
#include "lcd.h"
#include "dht20.h"
// Quản lý 4 nút nhấn ngoài (D7, D8, D9, D10) + 1 nút USER (PC13) nếu cần
#define NUM_BUTTONS 4

extern Button buttons[NUM_BUTTONS];
extern volatile uint8_t btn_flag[NUM_BUTTONS]; // Cờ báo nhấn nút cho FSM

// Quản lý 2 tuyến đèn giao thông
extern TrafficLight lane1;
extern TrafficLight lane2;

// Quản lý các Software Timer
extern TimerID timer_traffic;
extern TimerID timer_1s;
extern TimerID timer_blink; // nhịp nháy 500 ms ở chế độ chỉnh thời gian

// Chỉ số nút nhấn (khớp thứ tự buttons[] trong global.c) - xem spec.md mục 6.1
#define BTN_MODE 0 // D7: chuyển chế độ / xác nhận
#define BTN_NEXT 1 // D8: pha kế tiếp (manual) / chọn đèn (tuning)
#define BTN_UP   2 // D9: tăng thời gian
#define BTN_DOWN 3 // D10: giảm thời gian

// Hàm khởi tạo toàn bộ ngoại vi và task nền
void Global_Periprals_Init(I2C_HandleTypeDef *hi2c);
void Global_ButtonReadAll(void);
uint8_t Global_IsButtonPressed(uint8_t index);
void Global_ClearAllButtons(void);

// Đặt cặp trạng thái cho 2 tuyến, đảm bảo không bao giờ 2 tuyến cùng Xanh
void Global_SetTrafficPair(LightState l1, LightState l2);

// status cho các fsm tầng ứng dụng
extern int FSM_status;

#endif /* INC_GLOBAL_H_ */
