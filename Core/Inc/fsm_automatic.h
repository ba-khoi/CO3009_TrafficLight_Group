/*
 * fsm_automatic.h
 *
 *  Created on: 26 thg 11, 2026
 *      Author: Lenovo
 */

#ifndef INC_FSM_AUTOMATIC_H_
#define INC_FSM_AUTOMATIC_H_

#include "SoftwareTimer.h"
#include "TrafficLight.h"
#include "global.h"
#include "main.h"

#define INIT_FSM_AUTOMATIC   1

#define RED1_GREEN2 2
#define RED1_AMBER2 3
#define GREEN1_RED2 4
#define AMBER1_RED2 5

void fsm_automatic_run();


#endif /* INC_FSM_AUTOMATIC_H_ */
