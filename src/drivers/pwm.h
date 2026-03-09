// pwm.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#ifndef PWM_H
#define PWM_H

#include <stdint.h>

//=========================================
//        PORTD REGISTER MASKS & VALUES 
//=========================================
#define GPIO_PORTD_PIN_EN 	    0x00000002
#define GPIO_PORTD_AFSEL_VALUE  0x000000FF

//=========================================
//        PWM REGISTER MASKS & VALUES 
//=========================================
#define PERIOD            10000 // (40MHz / 2 (PWM Divider)) / 10000 (PERIOD) = 2000Hz PWM Frequency

#define CMPA_DUTY_CYCLE   125

void PortD_PWM_Init();

void PWM_M1_Init(void);

void PWM_M1_G0_Duty_Cycle(uint16_t duty_cycle);

void PWM_M1_G1_Duty_Cycle(uint16_t duty_cycle);

void Start_Left(void);
void Stop_Left(void);

void Start_Right(void);
void Stop_Right(void);

void Start_Both_Wheels(void);
void Stop_Both_Wheels(void);

void Set_Left_Speed(uint16_t duty);
void Set_Right_Speed(uint16_t duty);

#endif