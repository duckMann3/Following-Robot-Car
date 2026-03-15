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
#include "../tm4c123gh6pm.h"

#define RELOAD_TRIG                  400
#define NO_PRESCALE                  0x00000000
#define TIMER3_TAMR_TAMR_CNT_DWN     0x00000000
#define TIMER3_ENABLE_INTRPT_PRI_1  0x20000000
#define TIMER3_INTERPT_MASK_BITS    0x00FFFFFF

#define GPIO_PORTB_PIN_EN            0x00000040

void Busy_Wait_Delay(void);

//=========================================================
//        SWITCH DEBOUNCE: PORTF REGISTER MASKS & VALUES 
//=========================================================
#define SIMPLE_DEBOUNCE_GEN_DELAY 800000
void Simple_Btn_Debounce(void);

void Variable_Delay(uint8_t delay);

void PortB_Gptm_Init(void);

void Timer3A_init(void);

void Timer3A_Start(void);

#endif
