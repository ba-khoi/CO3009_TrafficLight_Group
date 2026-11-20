/*
 * button.h
 *
 *  Created on: Nov 20, 2026
 *      Author: Duy Khanh
 */

#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "SoftwareTimer.h"

#define Button_ACTIVE 0
#define Button_NORMAL 1
#define TimeHold 250
typedef enum{
	UNSTATBLE=0,
	STATBLE_NON_PRES,
	STATBLE_PRES,
}ButtonState;
typedef void (*ButtonCallback)(void);
typedef struct {
    GPIO_TypeDef* GPIOx;        // Cổng GPIO (GPIOA, GPIOB,...)
    uint16_t GPIO_Pin;          // Chân GPIO (GPIO_PIN_0,...)

    uint8_t debounce_buf[3];    // Bo dem loc
    ButtonState state;          // Trạng thái FSM nút nhấn
    uint32_t counter;           // Bo dem tang khi nhan giu

    ButtonCallback onPress;     // Hàm gọi khi Nhấn đơn
    ButtonCallback onLongPress; // Hàm gọi khi Nhấn giữ (Auto-repeat/Hold)
} Button;


void buttonInit(Button *btn, GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, ButtonCallback onPress, ButtonCallback onLongPress);
void ButtonReading(Button* btn);

#endif /* INC_BUTTON_H_ */

