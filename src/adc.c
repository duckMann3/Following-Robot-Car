// adc.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#include "adc.h"
//=========================================
//        PORTE REGISTER MASKS & VALUES 
//=========================================

void ADC0_Potentiometer_Seq3_Ch0(void) {
	SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R4; // activate clock for Port E
    while((SYSCTL_RCGCGPIO_R & SYSCTL_RCGCGPIO_R4) == 0) {} // wait for clock to be ready   
	// Basic GPIO Init:
	GPIO_PORTE_DIR_R   &= ~PORTE3;    // Make PE4 Input
	GPIO_PORTE_AFSEL_R |=  PORTE3;   // Enable Alternate Function
	GPIO_PORTE_DEN_R   &= ~PORTE3;   // Disable Digital I/O
	GPIO_PORTE_AMSEL_R |=  PORTE3;   // Enable Analog Function
	// ADC Init:
	// SYSCTL_RCGCADC_R    |= 0x01;      // ADC0
    SYSCTL_RCGC0_R |= 0x00010000;
    while((SYSCTL_RCGC0_R & 0x00010000) == 0) {} // wait for ADC0 clock to be ready
    SYSCTL_RCGC0_R &= ~0x00000300; // Configure 125ksps 
	ADC0_SSPRI_R        = 0x0123;    // Sequencer 3 is higher priority
	ADC0_ACTSS_R       &= ~0x0008;   // Disable sample sequencer 3
	ADC0_EMUX_R        &= ~0xF000;   // Seq3 is software trigger
	ADC0_SSMUX3_R       = 0x0;

	ADC0_SSCTL3_R       |= (1<<1) | (1<<2);     // No TS0 D0, yes IE0 END0
	ADC0_IM_R          &= ~0x0008;    // Disable SS3 Interrupts
	ADC0_ACTSS_R       |= 0x0008;     // Enable sample sequencer 3
    

	// ADC0_SSMUX3_R       = (ADC0_SSMUX3_R&0xFFFFFFF0) + 9; // Clear SS3 Field & set
}

uint32_t ADC0_InSeq3(void) {
    uint32_t result = 0;

    ADC0_PSSI_R = ADC0_PSSI_SS3_CH0; // Initiate SS3
    while((ADC0_RIS_R & ADC0_PSSI_SS3_CH0) == 0) {} // Wait for conversion to complete

    result = ADC0_SSFIFO3_R & 0xFFF; // Read 12-bit result
    ADC0_ISC_R |= ADC0_ISC_SS3; // Clear completion flag 
    return result;
}


