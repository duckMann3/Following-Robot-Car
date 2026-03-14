// LED_FSM.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#ifndef  LED_FSM_H
#define  LED_FSM_H
#include <stdint.h>
#include <stdio.h>
#include "../drivers/uart.h"

typedef enum {
    INACTIVE,
    ACTIVE_MODE_1,
    ACTIVE_MODE_2
} FOLLOWER_STATES;


void LED_State_Controller(FOLLOWER_STATES* State);

void LED_State_Control(FOLLOWER_STATES State);

void LED_State_Toggle_Handler(FOLLOWER_STATES* State);

void LED_State_Output(FOLLOWER_STATES State);

#endif