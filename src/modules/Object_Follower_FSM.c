// Object_Follower_FSM.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#include "Object_Follower_FSM.h"

Obj_Follower_State_t Obj_Follower_Read_Events(adc_readings_t adc_values) {
    Obj_Follower_State_t events = NO_OBJECT_DETECTED;
    if(adc_values.center > EMERGYENCY_STOP_10CM_MAX || adc_values.left > EMERGYENCY_STOP_10CM_MAX || adc_values.right > EMERGYENCY_STOP_10CM_MAX) {
        events = EMERGENCY_STOP;
    } else if (adc_values.center > DETECT_ON_MIN && adc_values.center < DETECT_ON_MAX) {
        if (adc_values.left > DETECT_ON_MIN && adc_values.left < DETECT_ON_MAX) {
            events = TURN_FACE_LEFT;
        } else if (adc_values.right > DETECT_ON_MIN && adc_values.right < DETECT_ON_MAX) {
            events = TURN_FACE_RIGHT;
        } else {
            events = FORWARD_BACK;
        }
    } else if ((adc_values.left > DETECT_ON_SIDE_MIN && adc_values.left < DETECT_ON_SIDE_MAX)) { 
        events = FORWARD_BACK_PIVOT_LEFT;
    } else if ((adc_values.right > DETECT_ON_SIDE_MIN && adc_values.right < DETECT_ON_SIDE_MAX)) { 
        events = FORWARD_BACK_PIVOT_RIGHT;
    } 
    return events;
}

void Object_Follower_FSM(FOLLOWER_STATES* State, Obj_Follower_State_t events, MotorController_t* motor, p_controller_t* p, adc_readings_t adc_values) {
    // uint32_t speed = 0;
    switch(events) {
        case NO_OBJECT_DETECTED:
            *motor = (MotorController_t){IDLE, {0, 0}};
            Stop_Both_Wheels();
            break;
        case FORWARD_BACK:
            Start_Both_Wheels();
            p -> error = p -> setpoint - adc_values.center;
            if(p -> error > 0) {
                motor -> state = FORWARD;
            } else {
                p -> error = p -> error * ERR_NORM;
                motor -> state = BACKWARD;
            } 
            motor -> speed[0] = p -> Kp*(p -> error);
            motor -> speed[1] = p -> Kp*(p -> error);
            break;
        case TURN_FACE_LEFT:
            Start_Both_Wheels();
            motor -> state = LEFT;
            p -> error = p -> setpoint - adc_values.left;
            p -> error = p -> error * ERR_NORM;
            motor -> speed[0] = p -> Kp*(p -> error);
            motor -> speed[1] = p -> Kp*(p -> error);
            break;
        case TURN_FACE_RIGHT:
            Start_Both_Wheels();
            motor -> state = RIGHT;
            p -> error = p -> setpoint - adc_values.right;
            p -> error = p -> error * ERR_NORM;
            motor -> speed[0] = p -> Kp*(p -> error);
            motor -> speed[1] = p -> Kp*(p -> error);
            break;
        case FORWARD_BACK_PIVOT_LEFT:
            Start_Both_Wheels();
            motor -> state = LEFT;
            p -> error = p -> setpoint - adc_values.left;
            if(p -> error > 0) {
                motor -> state = LEFT;
            } else {
                p -> error = p -> error * ERR_NORM;
                motor -> state = RIGHT;
            } 
            motor -> speed[0] = (p -> Kp)*(p -> error);
            motor -> speed[1] = (p -> Kp)*(p -> error)*0.15;
            break;
        case FORWARD_BACK_PIVOT_RIGHT:
            Start_Both_Wheels();
            motor -> state = RIGHT;
            p -> error = p -> setpoint - adc_values.right;
            if(p -> error > 0) {
                motor -> state = RIGHT;
            } else {
                p -> error = p -> error * ERR_NORM;
                motor -> state = LEFT;
            } 
            motor -> speed[0] = (p -> Kp)*(p -> error)*0.15;
            motor -> speed[1] = (p -> Kp)*(p -> error);
            break;
        case EMERGENCY_STOP:
            *State = INACTIVE;
            *motor = (MotorController_t){IDLE, {0, 0}};
            Stop_Both_Wheels();
            break;
    }
}