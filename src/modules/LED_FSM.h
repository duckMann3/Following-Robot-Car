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

#define NUM_STATE 4

/*
struct State {
    uint8_t Out;
    uint8_t Next[NUM_STATE]
}
 typedef const struct State STyp;

// States
enum Mode_Control_States {INACTIVE, ACTIVE_MODE_1, ACTIVE_MODE_2, DEFAULT};
  
STyp Mode_FSM[4] = {
    {RED,  {INACTIVE, INACTIVE, ACTIVE_MODE_1, DEFAULT}},
    {BLUE, {ACTIVE_MODE_1, ACTIVE_MODE_2, INACTIVE, DEFAULT}},
    {GREEN, {ACTIVE_MODE_2, ACTIVE_MODE_1, INACTIVE, DEFAULT}},
    {PURPLE, {DEFAULT, DEFAULT, DEFAULT, DEFAULT}}
};

enum Mode_Control_States current;

void ModeControl_Start(void){
    current = INACTIVE;
}

uint8_t GetInput(void){
    return (SW1 >> 3) | (SW2);
}

uint8_t Input;

void Mode_Control_FSM(void){
    LED_State_Output(Mode_FSM[current].Out);
    Input = GetInput();
    current = Mode_FSM[current].Next[Input];
}
*/

void LED_State_Control(FOLLOWER_STATES State);

void LED_State_Toggle_Handler(FOLLOWER_STATES* State);

void LED_State_Output(FOLLOWER_STATES State);

#endif