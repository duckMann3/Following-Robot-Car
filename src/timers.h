// timers.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#ifndef TIMERS_H
#define TIMERS_H

#include <stdint.h>

void Busy_Wait_Delay(void);

//=========================================================
//        SWITCH DEBOUNCE: PORTF REGISTER MASKS & VALUES 
//=========================================================
#define SIMPLE_DEBOUNCE_GEN_DELAY 800000
void Simple_Btn_Debounce(void);

void Variable_Delay(uint8_t delay);

#endif
