/*
 * display.h
 *
 *  Created on: 26 thg 11, 2026
 *      Author: Lenovo
 *
 *  Soạn nội dung LCD 16x2 theo chế độ hiện tại (spec.md mục 8).
 *  Lớp ứng dụng: KHÔNG gọi HAL, chỉ dùng API của lcd.h / dht20.h / global.h.
 */

#ifndef INC_DISPLAY_H_
#define INC_DISPLAY_H_

#include "global.h"

#define LCD_COLS 16

// Task scheduler, gọi mỗi 250 ms. Chỉ ghi xuống LCD dòng nào có nội dung thay đổi.
void display_run(void);

// Buộc vẽ lại cả 2 dòng ở lần display_run kế tiếp (vd. sau khi LCD_Clear)
void display_invalidate(void);

#endif /* INC_DISPLAY_H_ */
