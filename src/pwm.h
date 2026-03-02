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

// ********* Currently for Testing: Peer Review Needed *********
typedef enum {
    FORWARD = 1,
    BACKWARD = -1,
    STOP = 0
} DIRECTION;

//=========================================
//        PORTD REGISTER MASKS & VALUES 
//=========================================
#define PD0_PD1_EN 				0x02
#define GPIO_PORTD_AFSEL_VALUE  0x000000FF

void PortD_Init();

void PWM_M1_Init(void);

//=========================================
//        PWM REGISTER MASKS & VALUES 
//=========================================
// From Example Code: #define PERIOD 16000 // 1ms period (16MHz / 16,000 = 1kHz)
#define PERIOD 	   				250
#define CMPA_DUTY_CYCLE         125

void PWM_M1_G0_Duty_Cycle(uint16_t duty_cycle);

void PWM_M1_G1_Duty_Cycle(uint16_t duty_cycle);

void PWM_Motor_Enable(void);

void PWM_Motor_Disable(void);

#endif