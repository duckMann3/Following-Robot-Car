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
#include "../tm4c123gh6pm.h"

typedef struct {
    uint32_t ir_value[3];
    // Where ir_value[0] = center, 
    //       ir_value[1] = right, 
    //       ir_value[2] = left 
} adc_readings_t;

//=========================================
//        PORTE REGISTER MASKS & VALUES 
//=========================================
#define GPIO_PORTE_PIN_EN 0x0000000E

//=========================================
//        ADC1 REGISTER MASKS & VALUES 
//=========================================
#define READ_12_BIT               0xFFF
#define ADC1_ACTIVATE_SS2         0x00000004
#define ADC1_SAMPLE_SEQUENCE_MASK 0x00000004
#define ADC1_CONFIGURE_125KSPS    0x00000300
#define ADC1_EMUX_SS2_SFTWRE_TRIG 0x00000F00
#define ADC1_END_INTRPT_SET       0x00000006
#define ADC1_SSMUX2_CHANNELS      0x00000210

#define ADC1_SAMPLE_SEQUENCER_PRI 0x00003021
#define ADC1_SSMUX2_CHANNELS      0x00000210

//===================================================
//        TESTER CODE: ADC0 REGISTER MASKS & VALUES 
//===================================================
#define ADC0_SAMPLE_SEQUENCE_MASK 0x00000008
#define ADC0_PSSI_SS3_CH0         0x00000008 //Start sample Sequencer 3 
#define ADC0_ISC_SS3              0x00000008 //SS3 Interrupt Status and Clear
#define ADC0_CONFIGURE_125KSPS    0x00000300
#define ADC_END_INTRPT_SET        0x00000006


void PortE_Sharp_IR_Init(void);

// For Our Direct Project Specs **** Change this Comment After ****:
void ADC1_SharpIR_Seq2_Init(void);
void ADC1_SharpIR_Seq2_Enable(void);
void ADC1_SharpIR_Seq2_Disable(void);
uint32_t ADC1_Single_Channel_InSeq2(void);
void ADC1_Three_Channel_InSeq2_Test(unsigned long* left, unsigned long* center, unsigned long* right);
void ADC1_Three_Channel_InSeq2(adc_readings_t* readings);
// uint32_t ADC1_Three_Channel_InSeq2(adc_readings_t* readings); {

void ADC_Init298(void);
void ADC_In298(unsigned long *ain2, unsigned long *ain9, unsigned long *ain8);

#endif