// qei.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#ifndef QEI_H
#define QEI_H

#include <stdint.h>
#include <stdbool.h>
#include "../tm4c123gh6pm.h"

#define MAX_RESOLUTION 0xF9F


void QEI0_PortD_Init(void);
void QEI1_PortC_Init(void);
void QEIM0_Motor_1_Init(void);
void QEIM1_Motor_2_Init(void);
void QEI0_Direction_Control(void);
void QEI1_Direction_Control(void);
uint8_t QEI0_Get_Direction(void);
uint8_t QEI1_Get_Direction(void);
uint32_t QEI0_Get_Position(void);
uint32_t QEI1_Get_Position(void);
// bool QEI0_Get_Maximum_Position(void);
// bool QEI1_Get_Maximum_Position(void);

#endif