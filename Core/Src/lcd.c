/*
 * lcd.c
 *
 *  Created on: Nov 22, 2026
 *      Author: Duy Khanh
 */


#include "lcd.h"

static I2C_HandleTypeDef *lcd_i2c;

static void LCD_SendInternal(uint8_t data, uint8_t flags) {
    uint8_t up = data & 0xF0;
    uint8_t lo = (data << 4) & 0xF0;
    uint8_t data_arr[4];

    // Bit 3 (0x08) là Backlight, Bit 2 (0x04) là Enable (EN), Bit 0 là RS (flags)
    data_arr[0] = up | flags | 0x08 | 0x04;
    data_arr[1] = up | flags | 0x08;
    data_arr[2] = lo | flags | 0x08 | 0x04;
    data_arr[3] = lo | flags | 0x08;

    HAL_I2C_Master_Transmit(lcd_i2c, LCD_I2C_ADDR, data_arr, 4, 10);
}

static void LCD_SendCmd(uint8_t cmd) {
    LCD_SendInternal(cmd, 0x00); // RS = 0
}

static void LCD_SendData(uint8_t data) {
    LCD_SendInternal(data, 0x01); // RS = 1
}

void LCD_Init(I2C_HandleTypeDef *hi2c) {
    lcd_i2c = hi2c;
    // Chỉ gọi LCD_Init 1 lần trong main() trước khi vào Scheduler nên dùng HAL_Delay ở đây là hợp lệ
    HAL_Delay(50);
    LCD_SendCmd(0x30); HAL_Delay(5);
    LCD_SendCmd(0x30); HAL_Delay(1);
    LCD_SendCmd(0x30); HAL_Delay(10);
    LCD_SendCmd(0x20); HAL_Delay(10); // Chế độ 4-bit

    LCD_SendCmd(0x28); // 2 dòng, font 5x8
    LCD_SendCmd(0x08); // Tắt hiển thị
    LCD_SendCmd(0x01); HAL_Delay(2); // Xóa màn hình
    LCD_SendCmd(0x06); // Tự động dịch con trỏ sang phải
    LCD_SendCmd(0x0C); // Bật hiển thị, tắt con trỏ nhấp nháy
}

void LCD_Clear(void) {
    LCD_SendCmd(0x01);
    // Lưu ý: Không gọi LCD_Clear liên tục trong task để tránh nháy màn hình và trễ lệnh 2ms
}

void LCD_SetCursor(uint8_t row, uint8_t col) {
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    LCD_SendCmd(addr);
}

void LCD_PrintString(char *str) {
    while (*str) {
        LCD_SendData((uint8_t)(*str++));
    }
}
