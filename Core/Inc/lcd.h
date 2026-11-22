/*
 * lcd.h
 *
 *  Created on: Nov 22, 2026
 *      Author: Duy Khanh
 */

#ifndef INC_LCD_H_
#define INC_LCD_H_

#include "main.h"

// Thay 0x27 bằng địa chỉ 7-bit quét được ở Bước 3.4 (thường là 0x27 hoặc 0x3F)[cite: 1]
#define LCD_I2C_ADDR (0x27 << 1)

void LCD_Init(I2C_HandleTypeDef *hi2c);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_PrintString(char *str);


#endif /* INC_LCD_H_ */
