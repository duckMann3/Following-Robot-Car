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

void PortE_Init(void) {
	/* PortE Initialization for ADC1 SS2, Channels 0, 1, 2, 3 (PE3-0)
		- AIN0: PE3 (ADC1 Channel 0)
		- AIN1: PE2 (ADC1 Channel 1)
		- AIN2: PE1 (ADC1 Channel 2) 
	 */
	SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R4; // activate clock for Port E
    while((SYSCTL_RCGCGPIO_R & SYSCTL_RCGCGPIO_R4) == 0) {} // wait for clock to be ready   

	GPIO_PORTE_DIR_R   &= ~GPIO_PORTE_PE1_PE2_PE3_EN;    // Make PE4 Input
	GPIO_PORTE_AFSEL_R |=  GPIO_PORTE_PE1_PE2_PE3_EN;   // Enable Alternate Function
	GPIO_PORTE_DEN_R   &= ~GPIO_PORTE_PE1_PE2_PE3_EN;   // Disable Digital I/O
	GPIO_PORTE_AMSEL_R |=  GPIO_PORTE_PE1_PE2_PE3_EN;   // Enable Analog Function

	// Test Code: Initialize only PE3 for Potentiometer Code
	// GPIO_PORTE_DIR_R   &= ~GPIO_PORTE_PIN3_EN;    // Make PE4 Input
	// GPIO_PORTE_AFSEL_R |=  GPIO_PORTE_PIN3_EN;   // Enable Alternate Function
	// GPIO_PORTE_DEN_R   &= ~GPIO_PORTE_PIN3_EN;   // Disable Digital I/O
	// GPIO_PORTE_AMSEL_R |=  GPIO_PORTE_PIN3_EN;   // Enable Analog Function
}

// This code is for our Project 
void ADC1_SharpIR_Seq2(void) {
	/* ADC1 Initialization for 3x Sharp IR Sensors: 
		- ADC Module 1 (ADC1)
		- Sample Sequencer 2 (SS2) for 3 samples (Channels 0, 1, 2)
		- AIN0: PE3 (ADC1 Channel 0) - Front IR Sensor
		- AIN1: PE2 (ADC1 Channel 1) - Left IR Sensor
		- AIN2: PE1 (ADC1 Channel 2) - Right IR
	 */
    SYSCTL_RCGC0_R |= SYSCTL_RCGC0_ADC1;          // Set Clock for ADC1
    while((SYSCTL_RCGC0_R & SYSCTL_RCGC0_ADC1) == 0) {} // wait for ADC0 clock to be ready
    SYSCTL_RCGC0_R &= ~ADC1_CONFIGURE_125KSPS;    // Configure 125ksps 
	ADC1_SSPRI_R = ADC1_SAMPLE_SEQUENCER_PRI;     // Sequencer 3 is low priority (SS2 is higher) 
	ADC1_ACTSS_R &= ~ADC1_ACTIVATE_SS2;   		  // Disable Sample Sequencer 2
	ADC1_EMUX_R &= ~ADC1_EMUX_SS2_SFTWRE_TRIG;    // Seq2 is software trigger

	// Commented Out to Test Later: ADC0_SSMUX3_R       = (ADC0_SSMUX3_R&0xFFFFFFF0) + 9; // Clear SS3 Field & set
	ADC1_SSMUX2_R = ADC1_SSMUX2_CHANNELS;		 // Select Channels for SS2 (AIN2, AIN1, AIN0) 
	ADC1_SSCTL2_R |= ADC1_END_INTRPT_SET;        // No TS0 D0, yes IE0 END0
	ADC1_IM_R &= ~ADC1_ACTIVATE_SS2;             // Disable SS2 Interrupts
	// ADC1_ACTSS_R |= ADC1_ACTIVATE_SS2;           // Enable sample sequencer 3
}

uint32_t ADC1_InSeq2(void) {
	uint32_t result = 0;
	ADC1_PSSI_R = ADC1_ACTIVATE_SS2; 				  // Initiate SS2
	while((ADC1_RIS_R & ADC1_ACTIVATE_SS2) == 0) {}   // Wait for conversion to complete
	result = ADC1_SSFIFO2_R & 0xFFF; // Read 12-bit result (Left Sensor Value)	
	// *left = ADC1_SSFIFO2_R & 0xFFF; // Read Left Sensor Value
	// *center = (ADC1_SSFIFO2_R >> 16) & 0xFFF; // Read Center Sensor Value
	// *right = (ADC1_SSFIFO2_R >> 8) & 0xFFF; // Read Right Sensor Value

	ADC1_ISC_R = ADC1_ACTIVATE_SS2; 				  // Clear completion flag
	return result;
}

// Test Code:
void ADC0_Potentiometer_Seq3_Ch0(void) {
    SYSCTL_RCGC0_R |= 0x00010000;
    while((SYSCTL_RCGC0_R & 0x00010000) == 0) {} // wait for ADC0 clock to be ready
    SYSCTL_RCGC0_R &= ~0x00000300; // Configure 125ksps 
	ADC0_SSPRI_R = 0x0123;    // Sequencer 3 is higher priority
	ADC0_ACTSS_R &= ~ADC0_SAMPLE_SEQUENCE_MASK;   // Disable sample sequencer 3
	ADC0_EMUX_R &= ~ADC0_SAMPLE_SEQUENCE_MASK;   // Seq3 is software trigger

	// Commented Out to Test Later: ADC0_SSMUX3_R       = (ADC0_SSMUX3_R&0xFFFFFFF0) + 9; // Clear SS3 Field & set
	ADC0_SSMUX3_R = 0x0;

	ADC0_SSCTL3_R |= (1<<1) | (1<<2);     // No TS0 D0, yes IE0 END0
	ADC0_IM_R &= ~ADC0_SAMPLE_SEQUENCE_MASK;    // Disable SS3 Interrupts
	ADC0_ACTSS_R |=  ADC0_SAMPLE_SEQUENCE_MASK;     // Enable sample sequencer 3
}

// Test Code:
uint32_t ADC0_InSeq3(void) {
    uint32_t result = 0;

    ADC0_PSSI_R = ADC0_PSSI_SS3_CH0; // Initiate SS3
    while((ADC0_RIS_R & ADC0_PSSI_SS3_CH0) == 0) {} // Wait for conversion to complete

    result = ADC0_SSFIFO3_R & 0xFFF; // Read 12-bit result
    ADC0_ISC_R |= ADC0_ISC_SS3; // Clear completion flag 
    return result;
}


