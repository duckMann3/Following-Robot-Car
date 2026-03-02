// gpio.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

// 
#ifndef GPIO_H
#define  GPIO_H

#include <stdint.h>

typedef enum {
    INACTIVE,
    ACTIVE_MODE_1,
    ACTIVE_MODE_2
} FOLLOWER_STATES;

#define SW1_MASK             0x10
#define SW2_MASK             0x01

#define PF1                  (*((volatile uint32_t*)0x40025008))
#define PF2                  (*((volatile uint32_t*)0x40025010))
#define PF3                  (*((volatile uint32_t*)0x40025020))

#define SW1                  (*((volatile uint32_t*)0x40025040))
#define SW2                  (*((volatile uint32_t*)0x40025004))

void PortF_Init(void);

void Activate_SW_Intrpt(void);

void PortC_Init(void);

#endif
