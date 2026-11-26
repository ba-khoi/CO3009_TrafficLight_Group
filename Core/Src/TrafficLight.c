#include "TrafficLight.h"

// Bảng tra tổ hợp 2 bit (A, B) cho từng trạng thái đèn (cập nhật theo kết quả Bước 3.2)
// Thứ tự index khớp với enum LightState: 0=OFF, 1=RED, 2=AMBER, 3=GREEN
// Đã kiểm tra trên mạch: (A=0,B=1) là Vàng, (A=1,B=0) là Xanh
// (bản trước đảo ngược 2 tổ hợp này -> đèn Xanh/Vàng bị tráo so với LCD).
static const GPIO_PinState STATE_PIN_MAP[4][2] = {
    {GPIO_PIN_RESET, GPIO_PIN_RESET}, // LIGHT_OFF   (0,0)
    {GPIO_PIN_SET,   GPIO_PIN_SET},   // LIGHT_RED   (1,1)
    {GPIO_PIN_RESET, GPIO_PIN_SET},   // LIGHT_AMBER (0,1)
    {GPIO_PIN_SET,   GPIO_PIN_RESET}  // LIGHT_GREEN (1,0)
};

// Hàm nội bộ: Xuất tín hiệu ra chân GPIO
static void Traffic_WriteHardware(const TrafficLight* light, LightState state) {
    if (light == NULL || state > LIGHT_GREEN) return;
    HAL_GPIO_WritePin(light->hw.portA, light->hw.pinA, STATE_PIN_MAP[state][0]);
    HAL_GPIO_WritePin(light->hw.portB, light->hw.pinB, STATE_PIN_MAP[state][1]);
}

void Traffic_Init(TrafficLight* light, TrafficHardware hw, TimeLed time, TrafficLane lane) {
    if (light == NULL) return;
    light->hw = hw;
    light->time = time;
    light->lane = lane;
    Traffic_ChangeState(light, LIGHT_OFF);
}

uint32_t Traffic_GetTimeByState(const TrafficLight* light, LightState state) {
    if (light == NULL) return 0;
    switch (state) {
        case LIGHT_RED:   return light->time.Red;
        case LIGHT_AMBER: return light->time.Yellow;
        case LIGHT_GREEN: return light->time.Green;
        default:          return 0; // Với LIGHT_OFF trả về 0 để không bị tràn số
    }
}

void Traffic_ChangeState(TrafficLight* light, LightState state) {
    if (light == NULL) return;
    light->currentState = state;
    light->counter = Traffic_GetTimeByState(light, state);
    Traffic_WriteHardware(light, state); // Cập nhật đèn phần cứng ngay lập tức
}

void Traffic_SetTime(TrafficLight* light, TimeLed newTime) {
    if (light == NULL) return;
    light->time = newTime;
}

void Traffic_UpdateCounter(TrafficLight* light) {
    if (light == NULL) return;
    if (light->counter > 0) {
        light->counter--;
    }
}
