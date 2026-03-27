// Wall_Follower_FSM.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#include "Motor_Controller.h"
#include "PD_Controller.h"
#include "Wall_Follower_FSM.h"

void update_fsm(int event) {
    switch(event) {
        case 0:
            // Transition from IDLE to WALL_FOLLOW
            break;
        case 1:
            // Transition from WALL_FOLLOW to TURN
            break;
        case 2:
            // Transition from TURN to U_TURN
            break;
        case 3:
            // Transition from U_TURN to IDLE
            break;
        default:
            // Handle unexpected events
            break;
    }

}