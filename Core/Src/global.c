/*
 * global.c
 *
 *  Created on: Nov 22, 2026
 *      Author: Duy Khanh
 */


#include "global.h"
#include "fsm_automatic.h"

// Trạng thái hiện tại của toàn hệ thống, bật nguồn vào chế độ tự động
int FSM_status = INIT_FSM_AUTOMATIC;

Button buttons[NUM_BUTTONS];
volatile uint8_t btn_flag[NUM_BUTTONS] = {0};

TrafficLight lane1;
TrafficLight lane2;

TimerID timer_traffic;
TimerID timer_1s;
TimerID timer_blink;

// Các hàm callback nội bộ khi nhấn từng nút
static void OnBtn0_Press(void) { btn_flag[0] = 1; }
static void OnBtn1_Press(void) { btn_flag[1] = 1; }
static void OnBtn2_Press(void) { btn_flag[2] = 1; }
static void OnBtn3_Press(void) { btn_flag[3] = 1; }

void  Global_Periprals_Init(I2C_HandleTypeDef *hi2c) {
    // 1. Khởi tạo 4 nút nhấn (D7, D8, D9, D10)

    buttonInit(&buttons[0], D7_GPIO_Port,  D7_Pin,  OnBtn0_Press, NULL);
    buttonInit(&buttons[1], D8_GPIO_Port,  D8_Pin,  OnBtn1_Press, NULL);
    // UP/DOWN: giữ nút >= 1 s thì cứ 250 ms bật cờ 1 lần (như nhấn lặp) để chỉnh nhanh
    buttonInit(&buttons[2], D9_GPIO_Port,  D9_Pin,  OnBtn2_Press, OnBtn2_Press);
    buttonInit(&buttons[3], D10_GPIO_Port, D10_Pin, OnBtn3_Press, OnBtn3_Press);

    // 2. Khởi tạo 2 tuyến đèn giao thông (D3-D4 và D5-D6)
    TrafficHardware hw1 = {D3_GPIO_Port, D3_Pin, D4_GPIO_Port, D4_Pin};
    TrafficHardware hw2 = {D5_GPIO_Port, D5_Pin, D6_GPIO_Port, D6_Pin};
    TimeLed defaultTime = {5, 2, 3}; // Đỏ 5s, Vàng 2s, Xanh 3s

    Traffic_Init(&lane1, hw1, defaultTime, LANE_1);
    Traffic_Init(&lane2, hw2, defaultTime, LANE_2);

    // 3. Khởi tạo LCD và DHT20 trên bus I2C1

    LCD_Init(hi2c);
    LCD_SetCursor(0, 0);
    LCD_PrintString("SETUP LCD");
    DHT20_Init(hi2c);


}

// Hàm task đọc toàn bộ nút nhấn (chạy mỗi 10ms trên Scheduler)
void Global_ButtonReadAll(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        ButtonReading(&buttons[i]);
    }
}

// Hàm kiểm tra và tự động xóa cờ nút nhấn cho lớp FSM sử dụng
uint8_t Global_IsButtonPressed(uint8_t index) {
    if (index >= NUM_BUTTONS) return 0;
    if (btn_flag[index] == 1) {
        btn_flag[index] = 0;
        return 1;
    }
    return 0;
}

// Xoá cờ của mọi nút - gọi khi vào chế độ mới để lần nhấn cũ không bị xử lý lại
void Global_ClearAllButtons(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        btn_flag[i] = 0;
    }
}

// Đặt trạng thái cho cả 2 tuyến theo cách an toàn:
//  - Từ chối tổ hợp Xanh-Xanh (đặt cả 2 về Đỏ).
//  - Ghi tuyến KHÔNG chuyển sang Xanh trước, tuyến chuyển sang Xanh sau,
//    để giữa 2 lệnh ghi GPIO không có khoảnh khắc 2 tuyến cùng Xanh.
//  - Chỉ gọi Traffic_ChangeState cho tuyến đổi màu, nhờ đó tuyến giữ nguyên màu
//    không bị nạp lại bộ đếm ngược (vd. tuyến 1 Đỏ suốt 2 pha RED1_GREEN2 -> RED1_AMBER2).
void Global_SetTrafficPair(LightState l1, LightState l2) {
    if (l1 == LIGHT_GREEN && l2 == LIGHT_GREEN) {
        l1 = LIGHT_RED;
        l2 = LIGHT_RED;
    }

    if (l1 == LIGHT_GREEN) {
        if (lane2.currentState != l2) Traffic_ChangeState(&lane2, l2);
        if (lane1.currentState != l1) Traffic_ChangeState(&lane1, l1);
    } else {
        if (lane1.currentState != l1) Traffic_ChangeState(&lane1, l1);
        if (lane2.currentState != l2) Traffic_ChangeState(&lane2, l2);
    }
}
