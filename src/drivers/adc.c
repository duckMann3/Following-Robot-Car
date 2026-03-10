// adc.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#include "../tm4c123gh6pm.h"
#include "adc.h"

void PortE_Sharp_IR_Init(void) {
	/* PortE Initialization for ADC1 SS2, Channels 0, 1, 2, 3 (PE3-0)
		- AIN0: PE3 (ADC1 Channel 0)
		- AIN1: PE2 (ADC1 Channel 1)
		- AIN2: PE1 (ADC1 Channel 2) 
	 */
	SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R4; // activate clock for Port E
	while((SYSCTL_RCGCGPIO_R & SYSCTL_RCGCGPIO_R4) != SYSCTL_RCGCGPIO_R4) {} // wait for clock to be ready   

	GPIO_PORTE_DIR_R   &= ~GPIO_PORTE_PE1_PE2_PE3_EN;    // Make PE4 Input
	GPIO_PORTE_AFSEL_R |=  GPIO_PORTE_PE1_PE2_PE3_EN;   // Enable Alternate Function
	GPIO_PORTE_DEN_R   &= ~GPIO_PORTE_PE1_PE2_PE3_EN;   // Disable Digital I/O
	GPIO_PORTE_AMSEL_R |=  GPIO_PORTE_PE1_PE2_PE3_EN;   // Enable Analog Function
}

// Test Code:
void ADC0_Potentiometer_Seq3_Ch0(void) {
    SYSCTL_RCGC0_R &= ~0x00000300; // Configure 125ksps 
	ADC0_SSPRI_R = 0x0123;    // Sequencer 3 is higher priority
	ADC0_ACTSS_R &= ~ADC0_SAMPLE_SEQUENCE_MASK;   // Disable sample sequencer 3
	ADC0_EMUX_R &= ~ADC0_SAMPLE_SEQUENCE_MASK;   // Seq3 is software trigger

	SYSCTL_RCGC0_R |= SYSCTL_RCGC0_ADC0;
	while((SYSCTL_RCGC0_R & SYSCTL_RCGC0_ADC0) != SYSCTL_RCGC0_ADC0) {} // wait for ADC0 clock to be ready
    
	SYSCTL_RCGC0_R &= ~0x00000300; // Configure 125ksps 
	ADC0_SSPRI_R = 0x0123;    // Sequencer 3 is higher priority
	ADC0_ACTSS_R &= ~0x0008;   // Disable sample sequencer 3
	ADC0_EMUX_R &= ~0xF000;   // Seq3 is software trigger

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

    result = ADC0_SSFIFO3_R & READ_12_BIT; // Read 12-bit result
    ADC0_ISC_R |= ADC0_ISC_SS3; // Clear completion flag 
    return result;
}

void ADC1_SharpIR_Seq2_Init(void){
	/* ADC1 Initialization for 3x Sharp IR Sensors: 
		- ADC Module 1 (ADC1)
		- Sample Sequencer 2 (SS2) for 3 samples (Channels 0, 1, 2)
		- AIN0: PE3 (ADC1 Channel 0) - Front IR Sensor
		- AIN1: PE2 (ADC1 Channel 1) - Left IR Sensor
		- AIN2: PE1 (ADC1 Channel 2) - Right IR
	 */
	SYSCTL_RCGC0_R |= SYSCTL_RCGC0_ADC1;
	while((SYSCTL_RCGC0_R & SYSCTL_RCGC0_ADC1) != SYSCTL_RCGC0_ADC1); // wait for ADC1 clock to be ready
	
	SYSCTL_RCGC0_R &= ~SYSCTL_RCGC0_ADC1SPD_125K; // configure 125k samples per second
	ADC1_SSPRI_R    = ADC1_SAMPLE_SEQUENCER_PRI;  // set sequence 2 priority
	ADC1_ACTSS_R   &= ~ADC_ACTSS_ASEN2;           // disable sample sequencer 2
	ADC1_EMUX_R    &= ~ADC_EMUX_EM2_M;            // select sequence 2 as software trigger
	
	ADC1_SSMUX2_R  |= ADC1_SSMUX2_CHANNELS;  	  // Ain1 (PE2)
	ADC1_SSCTL2_R  |= ADC_END_INTRPT_SET; 	      // No TS0 D0, yes IE0 END0
	ADC1_IM_R      &= ~ADC_ACTSS_ASEN2; 		  // Disable SS2 interrupts
	ADC1_ACTSS_R   |= ADC_ACTSS_ASEN2; 		      // Enable sample sequencer 2
}

void ADC1_SharpIR_Seq2_Enable(void) {
	ADC1_ACTSS_R |= ADC_ACTSS_ASEN2; // Enable sample sequencer 2
}

void ADC1_SharpIR_Seq2_Disable(void) {
	ADC1_ACTSS_R &= ~ADC_ACTSS_ASEN2; // Disable sample sequencer 2
}

uint32_t ADC1_Single_Channel_InSeq2(void) {
	uint32_t result = 0;
	ADC1_PSSI_R = ADC_ACTSS_ASEN2; // Initiate SS2
	while ((ADC1_RIS_R & ADC_ACTSS_ASEN2) == 0){} // wait for conversion to complete
	result = ADC1_SSFIFO2_R & READ_12_BIT; // Read 12-bit result (left sensor value)
	ADC1_ISC_R = ADC_ACTSS_ASEN2;
	return result;
}

uint32_t ADC1_Three_Channel_InSeq2(unsigned long* left, unsigned long* center, unsigned long* right) {
	uint32_t result = 0;
	ADC1_PSSI_R = ADC_ACTSS_ASEN2; // Initiate SS2
	while ((ADC1_RIS_R & ADC_ACTSS_ASEN2) == 0){} // wait for conversion to complete
	// result = ADC1_SSFIFO2_R & READ_12_BIT; // Read 12-bit result (left sensor value)
	*left = ADC1_SSFIFO2_R & 0xFFF;
	*center = ADC1_SSFIFO2_R & 0xFFF;
	*right = ADC1_SSFIFO2_R  & 0xFFF;
		
	ADC1_ISC_R = ADC_ACTSS_ASEN2;
	return result;
}