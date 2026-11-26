#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include "main.h"

typedef enum {
    LANE_1 = 0,
    LANE_2 = 1
} TrafficLane;

typedef enum {
    LIGHT_OFF = 0,
    LIGHT_RED,
    LIGHT_AMBER,
    LIGHT_GREEN
} LightState;

typedef struct {
    uint32_t Red;
    uint32_t Yellow;
    uint32_t Green;
} TimeLed;

typedef struct {
    GPIO_TypeDef* portA;
    uint16_t pinA;
    GPIO_TypeDef* portB;
    uint16_t pinB;
} TrafficHardware;

typedef struct {
    TrafficHardware hw;       // Phần cứng 2 chân điều khiển
    TimeLed time;             // Thời gian cài đặt (tính bằng giây)
    uint32_t counter;         // Bộ đếm ngược hiện tại (giây)
    LightState currentState;  // Trạng thái đèn hiện tại
    TrafficLane lane;         // Tuyến đường (LANE_1 / LANE_2)
} TrafficLight;

// Các hàm giao tiếp (API) cho lớp FSM sử dụng
void Traffic_Init(TrafficLight* light, TrafficHardware hw, TimeLed time, TrafficLane lane);
void Traffic_ChangeState(TrafficLight* light, LightState state);
void Traffic_SetTime(TrafficLight* light, TimeLed newTime);
void Traffic_UpdateCounter(TrafficLight* light); // Gọi mỗi 1s để đếm ngược hiển thị LCD
uint32_t Traffic_GetTimeByState(const TrafficLight* light, LightState state);

#endif /* INC_TRAFFIC_LIGHT_H_ */
