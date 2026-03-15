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

void ADC_One_SharpIR_Read(void);
// void ADC_One_SharpIR_Output(void);
void ADC_One_SharpIR_Output(uint32_t adc_value);
void ADC1_Three_SharpIR_Output(uint32_t left, uint32_t center, uint32_t right);

// =========================================================
//       TEST FUNCTIONS FROM ADCOneSample & WALLFOLLOWER  
// =========================================================
// ADCOneSample: Median Filter Helper Functions:
uint16_t median(uint16_t u1, uint16_t u2, uint16_t u3);
uint16_t ReadADCMedianFilter_Single_Channel(void);

void ReadADCMedianFilter(unsigned long *ain2, unsigned long *ain9, unsigned long *ain8);

// WallFollower: Finite Impulse Response (FIR) & Infinite Impulse Response(IIR):
// NOTE: Input Values are technically incorrect: ain2, ain9, ain8 are the WRONG
//       channels. Our project uses ain0, ain1, ain2 CHANGE LATER.
// kind of filtering is required because the IR distance sensors
// output occasional erroneous spikes.  This is an FIR filter:
// y(n) = (x(n) + x(n-1))/2
// Assumes: ADC initialized by previously calling ADC_Init298()
void ReadADCFIRFilter(unsigned long *ain2, unsigned long *ain9, unsigned long *ain8);

// kind of filtering is required because the IR distance sensors
// output occasional erroneous spikes.  This is an IIR filter:
// y(n) = (x(n) + y(n-1))/2
// Assumes: ADC initialized by previously calling ADC_Init298()
void ReadADCIIRFilter(unsigned long *ain2, unsigned long *ain9, unsigned long *ain8);

void ReadADCMedianFilter_Test(unsigned long *ain2, unsigned long *ain9, unsigned long *ain8);

#endif