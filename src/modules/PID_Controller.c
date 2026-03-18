// PID_Controller.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#include "PID_Controller.h"

/*
real_t PID_Controller_Update(PID_Controller_t* pid, real_t error, real_t position) {
    real_t pTerm, dTerm, iTerm;
    pTerm = pid -> Kp * error; // Calc proportional term
    // Calc integral state with appropriate limiting:
    pid -> integrateState += error;
    // Limit the integrator state if necessary:
    if(pid -> integrateState > pid -> integrateMx) {
        pid -> integrateState = pid -> integrateMx;
    } else if(pid -> integrateState < pid -> integrateMin) {
        pid -> integrateState = pid -> integrateMin;
    }
    // Calculate the integral term:
    iTerm = pid -> integrateGain * pid -> integrateState;
    // Calc the derviative:
    dTerm = pid -> Kd * (pid -> derState - position);
    pid -> derState = position; // Update derivative state for next iteration
    return pTerm + iTerm + dTerm; // Return the sum of the three terms
    real_t pTerm, dTerm, iTerm;
    pTerm = pid->Kp * error;
    dTerm = pid->Kd * (position - pid->derState);
    iTerm = pid->Ki * pid->integrateState;

    // Update integrator state
    pid->integrateState += error;

    // Clamp integrator state
    if (pid->integrateState > pid->integrateMx) {
        pid->integrateState = pid->integrateMx;
    }
    if (pid->integrateState < pid->integrateMin) {
        pid->integrateState = pid->integrateMin;
    }

    // Update derivative state
    pid->derState = position;

    return pTerm + iTerm - dTerm;
}
*/

real_t PID_Controller_Update(PID_Controller_t* pid, real_t setpoint, real_t measurement) {
    real_t error = setpoint -measurement;

    // Proportional Term:
    real_t p = pid -> Kp * error;

    // Integral Term:
    pid -> integrator += pid -> Ki * error * pid -> Ts;

    // Derivative on Measurement:
    real_t derivative = (measurement - pid -> prev_measurement) / pid -> Ts;
    real_t d = -pid -> Kd * derivative;

    pid -> prev_measurement = measurement; // Update previous measurement for next iteration

    real_t u = p + pid -> integrator + d; // Compute raw output
    return u;
}

bool ADC_Read_Min(adc_readings_t* readings, Detect_Thresholds_t eval) {
    return (readings -> center > eval ||
            readings -> right  > eval ||
            readings -> left   > eval);
}

bool ADC_Read_Max(adc_readings_t* readings, Detect_Thresholds_t eval) {
    return (readings -> center < eval ||
            readings -> right  < eval ||
            readings -> left   < eval);
}

void Detect_Object_State(FOLLOWER_STATES* follower_state, adc_readings_t adc_values, ObjectState_t* object_state, uint32_t* ticks) {
    if((ADC_Read_Min(&adc_values, DETECT_ON_THRESHOLD_MIN) && ADC_Read_Max(&adc_values, DETECT_ON_THRESHOLD_MAX)) && *ticks > 10) {
        *object_state = OBJECT_IN_RANGE;
        *ticks = 0;
    } else if(ADC_Read_Min(&adc_values, EMERGYENCY_STOP_10CM_MAX) && *ticks > 5) {
        *object_state = OBJECT_OUT_OF_RANGE;
        *follower_state = INACTIVE;
        *ticks = 0;
    } else if (*ticks > 15) {
        *object_state = OBJECT_OUT_OF_RANGE;
        *ticks = 0;
    } // else {
        (*ticks)++;
    // }
    /*
    if((adc_value > DETECT_ON_THRESHOLD_MIN && adc_value < DETECT_ON_THRESHOLD_MAX) && *ticks > DETECT_ON_TICK_COUNT) {
        *state = OBJECT_IN_RANGE;
        *ticks = 0; // Reset ticks when object is detected
    } else {
        (*ticks)++; // Increment ticks when object is not detected
        if(*ticks > DETECT_OFF_TICK_COUNT) { // If object has been out of range for too long, consider it out of range
            *state = OBJECT_OUT_OF_RANGE;
        }
    }
    */
}