/*
 * fsm_manual.h
 *
 *  Created on: 26 thg 11, 2026
 *      Author: Lenovo
 */

#ifndef INC_FSM_MANUAL_H_
#define INC_FSM_MANUAL_H_

#include "SoftwareTimer.h"
#include "TrafficLight.h"
#include "global.h"
#include "main.h"

#define INIT_FSM_MANUAL   6

// Cùng vòng pha với chế độ tự động, nhưng chỉ chuyển khi nhấn BTN_NEXT
#define RED1_GREEN2_MAN 7
#define RED1_AMBER2_MAN 8
#define GREEN1_RED2_MAN 9
#define AMBER1_RED2_MAN 10


void fsm_manual_run();

#endif /* INC_FSM_MANUAL_H_ */
