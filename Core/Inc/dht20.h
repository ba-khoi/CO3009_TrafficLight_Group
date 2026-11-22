/*
 * dht20.h
 *
 *  Created on: Nov 22, 2026
 *      Author: Duy Khanh
 */

#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include "main.h"
#define DHT20_I2C_ADDR (0x38 << 1)

void DHT20_Init(I2C_HandleTypeDef *hi2c);
void DHT20_ReadTask(void);
float DHT20_GetTemperature(void);
float DHT20_GetHumidity(void);

#endif /* INC_DHT20_H_ */
