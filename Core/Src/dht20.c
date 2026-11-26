/*
 * dht20.c
 *
 *  Created on: Nov 22, 2026
 *      Author: Duy Khanh
 */


#include "dht20.h"

static I2C_HandleTypeDef *dht_i2c;
static float temperature = 0.0f;
static float humidity = 0.0f;
static uint8_t step = 0;  // 0: Trigger đo, 1: Đọc dữ liệu

void DHT20_Init(I2C_HandleTypeDef *hi2c) {
    dht_i2c = hi2c;
    HAL_Delay(100); // Chờ cảm biến ổn định nguồn lúc khởi động
    uint8_t status = 0;
    uint8_t cmd = 0x71;
    HAL_I2C_Master_Transmit(dht_i2c, DHT20_I2C_ADDR, &cmd, 1, 10);
    HAL_I2C_Master_Receive(dht_i2c, DHT20_I2C_ADDR, &status, 1, 10);
    // Nếu (status & 0x18) != 0x18 theo datasheet có thể cần reset thanh ghi 0x1B, 0x1C, 0x1E
}

void DHT20_ReadTask(void) {
    if (step == 0) {
        // Bước 1: Gửi lệnh yêu cầu đo
        uint8_t trigger_cmd[3] = {0xAC, 0x33, 0x00};
        if (HAL_I2C_Master_Transmit(dht_i2c, DHT20_I2C_ADDR, trigger_cmd, 3, 10) == HAL_OK) {
            step = 1;
        }
    } else {
        // Bước 2: Đọc 7 byte dữ liệu (đã qua >= 80ms từ lần gọi trước)
        uint8_t data[7] = {0};
        if (HAL_I2C_Master_Receive(dht_i2c, DHT20_I2C_ADDR, data, 7, 10) == HAL_OK) {
            if ((data[0] & 0x80) == 0) { // Bit 7 = 0 nghĩa là cảm biến đã đo xong
                uint32_t raw_humi = ((uint32_t)data[1] << 12) | ((uint32_t)data[2] << 4) | (data[3] >> 4);
                uint32_t raw_temp = (((uint32_t)data[3] & 0x0F) << 16) | ((uint32_t)data[4] << 8) | data[5];

                humidity = ((float)raw_humi / 1048576.0f) * 100.0f;
                temperature = ((float)raw_temp / 1048576.0f) * 200.0f - 50.0f;
            }
        }
        step = 0; // Quay lại bước trigger cho chu kỳ kế tiếp
    }
}

float DHT20_GetTemperature(void) { return temperature; }
float DHT20_GetHumidity(void)    { return humidity; }
