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

	GPIO_PORTE_DIR_R   &= ~GPIO_PORTE_PIN_EN;    // Make PE4 Input
	GPIO_PORTE_AFSEL_R |=  GPIO_PORTE_PIN_EN;   // Enable Alternate Function
	GPIO_PORTE_DEN_R   &= ~GPIO_PORTE_PIN_EN;   // Disable Digital I/O
}

void ADC1_SharpIR_Seq2_Init(void){
	/* ADC1 Initialization for 3x Sharp IR Sensors: 
		- ADC Module 1 (ADC1)
		- Sample Sequencer 2 (SS2) for 3 samples (Channels 0, 1, 2)
		- AIN0: PE3 (ADC1 Channel 0) - Front IR Sensor
		- AIN1: PE2 (ADC1 Channel 1) - Left IR Sensor
		- AIN2: PE1 (ADC1 Channel 2) - Right IR
	 */
	SYSCTL_RCGCADC_R |= SYSCTL_RCGCADC_R1; 		  // Activate ADC1
	while((SYSCTL_RCGCADC_R & SYSCTL_RCGCADC_R1) != SYSCTL_RCGCADC_R1) {} // wait for ADC1 clock to be ready

	GPIO_PORTE_AMSEL_R |=  GPIO_PORTE_PIN_EN;   // Enable Analog Function
	
	ADC1_ACTSS_R &= ~ADC_ACTSS_ASEN2; 		    // Disable sample sequencer 2
	ADC1_EMUX_R = (ADC1_EMUX_R & 0xFFFF0FFF) + 0x0500; // Timer Trigger            // select sequence 2 as software trigger

	ADC1_SSMUX2_R = ADC1_SSMUX2_CHANNELS;  	  // Ain1 (PE2) first, Ain0 (PE3) second, Ain2 (PE1) third
	ADC1_SSCTL2_R |= 0x00000600; 	           // No TS0 D0, yes IE0 END0

	ADC1_PC_R &= ~ADC_PC_SR_125K; 			  // Configure for 125K samples/sec
	ADC1_PC_R |= ADC_PC_SR_125K; 			  // Configure for 125K samples/sec

	ADC1_SSPRI_R = ADC1_SAMPLE_SEQUENCER_PRI;  // set sequence 2 priority
	ADC1_IM_R |= ADC_IM_MASK2; 		  // Disable SS2 interrupts

	ADC1_ACTSS_R |= ADC_ACTSS_ASEN2; 		      // Enable sample sequencer 2
	ADC1_ISC_R = ADC_ISC_IN2; 		  // Clear any prior SS2 interrupts
	NVIC_PRI4_R = (NVIC_PRI4_R & 0xFFFF00FF) | 0x00004000; // ADC1 Seq2 priority 2
	NVIC_EN1_R = (1 << (50-32));
}

void ADC1_Three_Channel_InSeq2_Test(adc_readings_t* readings) {
	ADC1_PSSI_R |= ADC_ACTSS_ASEN2; // Initiate SS2
	while ((ADC1_RIS_R & ADC_ACTSS_ASEN2) == 0){} // wait for conversion to complete
	
	readings -> center = ADC1_SSFIFO2_R & 0xFFF;
	readings -> right  = ADC1_SSFIFO2_R & 0xFFF;
	readings -> left   = ADC1_SSFIFO2_R & 0xFFF;
	ADC1_ISC_R = ADC_ACTSS_ASEN2;
}

void ADC1_Three_Channel_InSeq2(uint32_t *center, uint32_t *right, uint32_t *left) {
	*right = ADC1_SSFIFO2_R & 0xFFF;
	*left  = ADC1_SSFIFO2_R & 0xFFF;
	*center   = ADC1_SSFIFO2_R & 0xFFF;
	ADC1_ISC_R = ADC_ACTSS_ASEN2;
}

