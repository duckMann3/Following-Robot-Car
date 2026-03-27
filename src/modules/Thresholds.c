// Thresholds.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#include "Thresholds.h"
bool ADC_Read_Min(adc_readings_t* readings, Detect_Thresholds_t eval) {
    return (readings -> center > eval ||
            readings -> right  > eval ||
            readings -> left   > eval);
}

bool ADC_Within_Threshold(uint32_t value, Detect_Thresholds_t min, Detect_Thresholds_t max) {
    return value > min && value < max;
}

bool ADC_Read_Detect(adc_readings_t* readings) {
    return (readings -> center > DETECT_ON_THRESHOLD_MIN && readings -> center < DETECT_ON_THRESHOLD_MAX) ||
           (readings -> right  > DETECT_ON_SIDE_MIN && readings -> right  < DETECT_ON_SIDE_MAX) ||
           (readings -> left   > DETECT_ON_SIDE_MIN && readings -> left   < DETECT_ON_SIDE_MAX);
}

void Detect_Object_State(FOLLOWER_STATES* follower_state, adc_readings_t adc_values, ObjectState_t* object_state, uint32_t* ticks) {
    if(ADC_Read_Detect(&adc_values)  && *ticks > DETECT_ON_TICK_COUNT) {
        *object_state = OBJECT_IN_RANGE;
        *ticks = 0;
    } else if(ADC_Read_Min(&adc_values, EMERGYENCY_STOP_10CM_MAX) && *ticks > DETECT_EMERGENCY_TICK_COUNT) {
        *object_state = OBJECT_OUT_OF_RANGE;
        *follower_state = INACTIVE;
        *ticks = 0;
    } else if (*ticks > DETECT_OFF_TICK_COUNT) {
        *object_state = OBJECT_OUT_OF_RANGE;
        *ticks = 0;
    }  
    (*ticks)++;
}