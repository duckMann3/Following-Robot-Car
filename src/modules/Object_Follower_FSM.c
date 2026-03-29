#include "Object_Follower_FSM.h"

Obj_Follower_State_t ADC_Read_Events(adc_readings_t adc_values) {
    Obj_Follower_State_t events = NO_OBJECT_DETECTED;
    if(adc_values.center > EMERGYENCY_STOP_10CM_MAX
            || adc_values.left > EMERGYENCY_STOP_10CM_MAX 
            || adc_values.right > EMERGYENCY_STOP_10CM_MAX) {
        events = EMERGENCY_STOP;
    }

    if (adc_values.center > DETECT_ON_MIN && adc_values.center < DETECT_ON_MAX) {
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
    switch(events) {
        case NO_OBJECT_DETECTED:
            *motor = (MotorController_t){IDLE, {0, 0}};
            Stop_Both_Wheels();
            break;
        case FORWARD_BACK:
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
            motor -> state = LEFT;
            p -> error = p -> setpoint - adc_values.left;
            p -> error = p -> error * ERR_NORM;
            motor -> speed[0] = p -> Kp*(p -> error);
            motor -> speed[1] = p -> Kp*(p -> error);
            break;
        case TURN_FACE_RIGHT:
            motor -> state = RIGHT;
            p -> error = p -> setpoint - adc_values.right;
            p -> error = p -> error * ERR_NORM;
            motor -> speed[0] = p -> Kp*(p -> error);
            motor -> speed[1] = p -> Kp*(p -> error);
            break;
        case FORWARD_BACK_PIVOT_LEFT:
            motor -> state = LEFT;
            p -> error = p -> setpoint - adc_values.left;
            if(p -> error > 0) {
                motor -> state = RIGHT;
            } else {
                p -> error = p -> error * ERR_NORM;
                motor -> state = BACKWARD;
            } 
            motor -> speed[0] = ((p -> Kp)/3)*(p -> error);
            motor -> speed[1] = ((p -> Kp)/3)*(p -> error);
            break;
        case FORWARD_BACK_PIVOT_RIGHT:
            motor -> state = RIGHT;
            p -> error = p -> setpoint - adc_values.right;
            if(p -> error > 0) {
                motor -> state = LEFT;
            } else {
                p -> error = p -> error * ERR_NORM;
                motor -> state = BACKWARD;
            } 
            motor -> speed[0] = ((p -> Kp)/3)*(p -> error);
            motor -> speed[1] = ((p -> Kp)/3)*(p -> error);
            break;
        case EMERGENCY_STOP:
            *State = INACTIVE;
            *motor = (MotorController_t){IDLE, {0, 0}};
            Stop_Both_Wheels();
            break;
        default:
            *motor = (MotorController_t){IDLE, {0, 0}};
            Stop_Both_Wheels();
            break;
    }
}