/*
 * SoftwareTimer.h
 *
 *  Created on: Nov 20, 2026
 *      Author: Duy Khanh
 */

#ifndef INC_SOFTWARETIMER_H_
#define INC_SOFTWARETIMER_H_

#include "main.h"

#define MAX_TIMERS 10
#define INVALID 255

#define BaseTick 10

typedef uint8_t TimerID;

uint8_t isTimerExpired(TimerID id);
TimerID CreateTimer(uint32_t delay, uint32_t Period);
uint8_t DeleteTimer(TimerID id);
void SetTimer(TimerID id );
void SetTimer_With_duration(TimerID id, uint32_t duration);
void Software_timer_init();
void TimerRun();



#endif /* INC_SOFTWARETIMER_H_ */
