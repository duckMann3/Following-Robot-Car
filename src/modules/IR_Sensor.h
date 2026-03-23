// IR_Sensor.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#ifndef IR_SENSOR_H
#define IR_SENSOR_H

#include <stdint.h>
#include <stdio.h>
#include "../drivers/uart.h"
#include "../drivers/adc.h"

// =========================================================
//       TEST FUNCTIONS FROM ADCOneSample & WALLFOLLOWER  
// =========================================================
// ADCOneSample: Median Filter Helper Functions:
uint16_t median(uint16_t u1, uint16_t u2, uint16_t u3);

void ReadADCMedianFilter(adc_readings_t* readings);

#endif