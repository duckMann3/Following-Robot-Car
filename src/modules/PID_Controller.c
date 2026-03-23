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

// real_t PID_Controller_Update(PID_Controller_t* pid, real_t setpoint, real_t measurement) {
//     real_t error = setpoint -measurement;
// 
//     // Proportional Term:
//     real_t p = pid -> Kp * error;
// 
//     // Integral Term:
//     pid -> integrator += pid -> Ki * error * pid -> Ts;
// 
//     // Derivative on Measurement:
//     real_t derivative = (measurement - pid -> prev_measurement) / pid -> Ts;
//     real_t d = -pid -> Kd * derivative;
// 
//     pid -> prev_measurement = measurement; // Update previous measurement for next iteration
// 
//     real_t u = p + pid -> integrator + d; // Compute raw output
//     return u;
// }

uint32_t PID_Controller_Update(P_Controller_t* pid, adc_readings_t adc_values, adc_readings_t error) {
    // Update PID Controller State:
    pid -> measurement = adc_values.center; // Use center sensor for distance control
    pid -> error = error.center;            // Error is the difference between setpoint and measurement

    // Proportional Control Output:
    uint32_t output = (uint32_t)(pid -> Kp * pid -> error);

    // Ensure output is non-negative and within bounds (0 to 10000 for PWM duty cycle):
    if (output > 10000) {
        output = 10000;
    }
    return output;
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
    }  
    (*ticks)++;
}