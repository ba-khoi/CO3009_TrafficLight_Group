/*
 * SoftwareTimer.c
 *
 *  Created on: Nov 20, 2026
 *      Author: Duy Khanh
 */

#include "SoftwareTimer.h"

typedef struct{
	volatile uint8_t flag;
	volatile uint32_t counter;
	uint32_t Period;
	uint8_t isActive;
}SoftwareTimer;




static SoftwareTimer TimerManager[MAX_TIMERS];

void Software_timer_init(){
	for(int i=0 ;i < MAX_TIMERS ; i++){
		TimerManager[i].Period =0;
		TimerManager[i].flag =0;
		TimerManager[i].counter =0;
		TimerManager[i].isActive =0;
	}
}
TimerID CreateTimer(uint32_t delay, uint32_t Period){
	for(uint8_t i = 0; i< MAX_TIMERS ;i++){
		if(TimerManager[i].isActive==0){
			TimerManager[i].Period=Period;
			TimerManager[i].isActive=1;
			if (delay == 0) {
				TimerManager[i].counter = 0;
				TimerManager[i].flag = 1;
			} else {
				TimerManager[i].counter = (delay + BaseTick - 1) / BaseTick;// Lam tron
				TimerManager[i].flag = 0;
			}
			return i;
		}else continue;
	}
	return INVALID;
}
uint8_t DeleteTimer(TimerID id){
	if(id >=MAX_TIMERS||TimerManager[id].isActive==0){
		return 0;
	}
	else{
		TimerManager[id].isActive=0;
		TimerManager[id].flag = 0;
		return 1;
	}
}
void SetTimer(TimerID id){
	if ( id >= MAX_TIMERS || TimerManager[id].isActive == 0) return ;
	if(TimerManager[id].Period==0) {
		DeleteTimer(id);
		return ;
	}
	TimerManager[id].counter= TimerManager[id].Period/BaseTick;
	TimerManager[id].flag=0;
}
void SetTimer_With_duration(TimerID id, uint32_t duration){
	if ( id >= MAX_TIMERS || TimerManager[id].isActive == 0) return ;
	TimerManager[id].Period = duration;
	TimerManager[id].counter= TimerManager[id].Period/BaseTick;
	TimerManager[id].flag=0;
}
uint8_t isTimerExpired(TimerID id) {
    if ( id >= MAX_TIMERS || TimerManager[id].isActive == 0) {
        return 0;
    }

    if (TimerManager[id].flag == 1) {
        return 1;
    }
    return 0;
}
void TimerRun(){
	for(uint8_t i =0; i< MAX_TIMERS ; i++){
		if(TimerManager[i].isActive==1){
			if(TimerManager[i].counter>0){
				TimerManager[i].counter--;
				if(TimerManager[i].counter <=0){
					TimerManager[i].flag=1;
				}
			}
		}
	}
}

