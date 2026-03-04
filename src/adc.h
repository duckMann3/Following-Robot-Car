// adc.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#ifndef ADC_H
#define ADC_H

#include <stdint.h>
#include "tm4c123gh6pm.h"


//=========================================
//        PORTE REGISTER MASKS & VALUES 
//=========================================
#define GPIO_PORTE_PIN3_EN 0x08
#define GPIO_PORTE_PE1_PE2_PE3_EN 0x0E

void PortE_Init(void);

#define ADC0_PSSI_SS3_CH0 0x00000008 //Start sample Sequencer 3 
#define ADC0_ISC_SS3      0x00000008 //SS3 Interrupt Status and Clear

void ADC1_Seq2_Ch0(void);
void ADC0_Potentiometer_Seq3_Ch0(void);
uint32_t ADC0_InSeq3(void);


#endif