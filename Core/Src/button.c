/*
 * button.c
 *
 *  Created on: Nov 20, 2026
 *      Author: Duy Khanh
 */


#include "button.h"
void buttonInit(Button *btn, GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, ButtonCallback onPress, ButtonCallback onLongPress) {
    if (btn == NULL) return;

    btn->GPIOx = GPIOx;
    btn->GPIO_Pin = GPIO_Pin;

    // Khởi tạo trạng thái ban đầu là không nhấn
    uint8_t inactive_level = Button_NORMAL;
    btn->debounce_buf[0] = inactive_level;
    btn->debounce_buf[1] = inactive_level;
    btn->debounce_buf[2] = inactive_level;

    btn->state = STATBLE_NON_PRES;
    btn->counter = 0;

    btn->onPress = onPress;
    btn->onLongPress = onLongPress;
}
void ButtonReading(Button* btn) {
    if (btn == NULL) return;
    btn->debounce_buf[0] = btn->debounce_buf[1];
    btn->debounce_buf[1] = btn->debounce_buf[2];
    btn->debounce_buf[2] = HAL_GPIO_ReadPin(btn->GPIOx, btn->GPIO_Pin);

    // Chỉ xử lý khi 3 lần đọc liên tiếp giống nhau (ổn định 30ms)
    if ((btn->debounce_buf[0] == btn->debounce_buf[1]) &&
        (btn->debounce_buf[1] == btn->debounce_buf[2])) {

        if (btn->debounce_buf[2] == Button_NORMAL) {
            btn->state = STATBLE_NON_PRES;
            btn->counter = 0;
        } else {
            if (btn->state != STATBLE_PRES) {
                // Nhấn đơn lần đầu
                btn->state = STATBLE_PRES;
                btn->counter = 0;
                if (btn->onPress != NULL) {
                    btn->onPress();
                }
            } else {
                // Đang nhấn giữ
                btn->counter++;
                if (btn->counter >= (1000 / BaseTick)) {
                    if ((btn->counter - (1000 / BaseTick)) % (TimeHold / BaseTick) == 0) { // Lặp lại mỗi 250ms
                        if (btn->onLongPress != NULL) {
                            btn->onLongPress();
                        }
                        btn->counter = 1000 / BaseTick;
                    }
                }
            }
        }
    }
}
