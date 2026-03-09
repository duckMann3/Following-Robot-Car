
#ifndef IR_SENSOR_H
#define IR_SENSOR_H
#include <stdint.h>
#include <stdio.h>
#include "../drivers/uart.h"

//typedef struct {
//} IR_SENSORS_t;

volatile uint32_t pot_adc_value = 0;
	
volatile uint32_t ir_adc_value = 0;

void ADC_Potentiometer_Read(void);
void ADC_Potentiometer_Output(void);

void ADC_One_SharpIR_Read(void);
void ADC_One_SharpIR_Output(void);

// =========================================================
//       TEST FUNCTIONS FROM ADCOneSample & WALLFOLLOWER  
// =========================================================
// ADCOneSample: Median Filter Helper Functions:
uint16_t median(uint16_t u1, uint16_t u2, uint16_t u3);
uint16_t ReadADCMedianFilter(void);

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


#endif