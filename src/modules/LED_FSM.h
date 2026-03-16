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

#define NUM_STATE 3

/*
struct State {
    uint8_t Out;
    uint8_t Next[NUM_STATE]
}
 typedef const struct State STyp;

//
enum Mode_Control_States {INACTIVE, ACTIVE_MODE_1, ACTIVE_MODE_2};
  

STyp Mode_FSM[3] = {
    {RED,  {INACTIVE, ACTIVE_MODE_1, ACTIVE_MODE_2}},
    {BLUE, {INACTIVE, ACTIVE_MODE_1, ACTIVE_MODE_2}},
    {GREEN,{INACTIVE, ACTIVE_MODE_1, ACTIVE_MODE_2}}
};
*/

void LED_State_Control(FOLLOWER_STATES State);

void LED_State_Toggle_Handler(FOLLOWER_STATES* State);

void LED_State_Output(FOLLOWER_STATES State);

#endif