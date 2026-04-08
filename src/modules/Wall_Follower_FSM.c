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
#include "Wall_Follower_FSM.h"

Wall_Follower_States_t Wall_Followe_Read_Events(adc_readings_t adc_values, Wall_Flag_t* Set_Flag) {
    Wall_Follower_States_t event = NO_WALL_FOUND;
 
    if(adc_values.left > WALL_SIDE_MIN && adc_values.left < WALL_SIDE_MAX) {
        if(*Set_Flag == NOT_SET) {
            *Set_Flag = LEFT_WALL;
        }
        event = WALL_FOUND;
    } else if(adc_values.right > WALL_SIDE_MIN && adc_values.right < WALL_SIDE_MAX) {
        if(*Set_Flag == NOT_SET) {
            *Set_Flag = RIGHT_WALL;
        }
        event = WALL_FOUND;
    } else if (*Set_Flag != NOT_SET) {
        event = U_TURN;
    }

    if(adc_values.center > WALL_FOUND_MAX) {
        event = TURN;
    }

    return event;
}

void Wall_Follower_FSM(Wall_Follower_States_t events, Wall_Flag_t Set_Flag, MotorController_t* motor, pd_controller_t* pd, adc_readings_t adc_values) {
    static uint8_t turn_ticks = 0;
    switch(events) {
        case NO_WALL_FOUND:
            *motor = (MotorController_t){IDLE, {0, 0}};
            Stop_Both_Wheels();
            break;
        case WALL_FOUND:
            Start_Both_Wheels();
            motor -> state = FORWARD;
            if(Set_Flag == LEFT_WALL) {
                motor -> speed[0] = BASE_SPEED + Update_PD(pd, adc_values.left);
                motor -> speed[1] = BASE_SPEED - Update_PD(pd, adc_values.left);
            }  
            if(Set_Flag == RIGHT_WALL) { 
                motor -> speed[0] = BASE_SPEED - (Update_PD(pd, adc_values.right) + 225);
                motor -> speed[1] = BASE_SPEED + Update_PD(pd, adc_values.right);
            }
            break;
        case TURN:
            Start_Both_Wheels();
            if(Set_Flag == LEFT_WALL)  *motor = (MotorController_t){RIGHT, {BASE_LOW, BASE_SHARP}};
            if(Set_Flag == RIGHT_WALL) *motor = (MotorController_t){LEFT, {BASE_SHARP + 1000, BASE_LOW + 300}};
            break;
        case U_TURN:
            Start_Both_Wheels();
            if(Set_Flag == LEFT_WALL) { 
                turn_ticks++;
                motor -> state = FORWARD;
                motor -> speed[0] = BASE_SPEED + 2.5*Update_PD(pd, adc_values.left);
                motor -> speed[1] = BASE_SPEED - 0.5*Update_PD(pd, adc_values.left);
                if(turn_ticks >= TICKS) {
                    motor -> state = LEFT;
                    turn_ticks = 0;
                }
            }
            if(Set_Flag == RIGHT_WALL) { 
                turn_ticks++;
                motor -> state = FORWARD;
                motor -> speed[0] = BASE_SPEED - 0.5*Update_PD(pd, adc_values.right);
                motor -> speed[1] = BASE_SPEED + 2.5*Update_PD(pd, adc_values.right);
                if(turn_ticks >= TICKS) {
                    motor -> state = RIGHT;
                    turn_ticks = 0;
                }
            }
            break;
        default:
            *motor = (MotorController_t){IDLE, {0, 0}};
            Stop_Both_Wheels();
            break;
    }
}