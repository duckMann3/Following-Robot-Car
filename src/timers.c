// timers.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#include "timers.h"

void Busy_Wait_Delay(void) {
    uint32_t volatile time = 0;
    time = 727240*100/91; // 0.5 sec
    while(time){
        time--;
    }
    for(time = 0; time < 1000; time+=10) {}
}

//=========================================================
//        SWITCH DEBOUNCE: PORTF REGISTER MASKS & VALUES 
//=========================================================
#define SIMPLE_DEBOUNCE_GEN_DELAY 800000

void Simple_Btn_Debounce(void) {
	// simple debouncing code: generate 20ms to 30ms delay
    for(uint32_t time=0; time < SIMPLE_DEBOUNCE_GEN_DELAY; time++) {}
}