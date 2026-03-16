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
	// SYSCTL_RCGC0_R |= SYSCTL_RCGC0_ADC1;
	// while((SYSCTL_RCGC0_R & SYSCTL_RCGC0_ADC1) != SYSCTL_RCGC0_ADC1); // wait for ADC1 clock to be ready
	
	SYSCTL_RCGCADC_R |= SYSCTL_RCGCADC_R1; 		  // Activate ADC1
	while((SYSCTL_RCGCADC_R & SYSCTL_RCGCADC_R1) != SYSCTL_RCGCADC_R1) {} // wait for ADC1 clock to be ready
	GPIO_PORTE_AMSEL_R |=  GPIO_PORTE_PIN_EN;   // Enable Analog Function
	ADC1_PC_R &= ~ADC_PC_SR_125K; 			  // Configure for 125K samples/sec
	ADC1_PC_R |= ADC_PC_SR_125K; 			  // Configure for 125K samples/sec

	ADC1_SSPRI_R    = ADC1_SAMPLE_SEQUENCER_PRI;  // set sequence 2 priority
	ADC1_ACTSS_R   &= ~ADC_ACTSS_ASEN2;           // disable sample sequencer 2
	ADC1_EMUX_R    &= ~ADC_EMUX_EM2_M;            // select sequence 2 as software trigger
	// ADC1_EMUX_R    &= ~ADC_EMUX_EM2_TIMER;		  // select sequence 2 as timer trigger
	// ADC1_EMUX_R = (ADC1_EMUX_R & ~ADC_EMUX_EM2_M) | ADC_EMUX_EM2_TIMER;

	ADC1_SSMUX2_R  = ADC1_SSMUX2_CHANNELS;  	  // Ain1 (PE2) first, Ain0 (PE3) second, Ain2 (PE1) third
	ADC1_SSCTL2_R  |= 0x0600; 	      // No TS0 D0, yes IE0 END0

	ADC1_IM_R      &= ~ADC_ACTSS_ASEN2; 		  // Disable SS2 interrupts
	// ADC1_ISC_R      = ADC_ACTSS_ASEN2; 		  // Clear any prior SS2 interrupts
	ADC1_IM_R      |= ADC_IM_MASK2; 		  // Disable SS2 interrupts
	ADC1_ACTSS_R   |= ADC_ACTSS_ASEN2; 		      // Enable sample sequencer 2
	NVIC_PRI4_R = (NVIC_PRI4_R & 0xFFFF00FF) | 0x00004000; // ADC1 Seq2 priority 2
	NVIC_EN1_R |= (1 << (48 - 32));                       // Enable IRQ 48 = ADC1SS2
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

void ADC1_Three_Channel_InSeq2_Test(adc_readings_t* readings) {
	ADC1_PSSI_R |= ADC_ACTSS_ASEN2; // Initiate SS2
	while ((ADC1_RIS_R & ADC_ACTSS_ASEN2) == 0){} // wait for conversion to complete
	
	readings -> center = ADC1_SSFIFO2_R & 0xFFF;
	readings -> right  = ADC1_SSFIFO2_R & 0xFFF;
	readings -> left   = ADC1_SSFIFO2_R & 0xFFF;
	ADC1_ISC_R = ADC_ACTSS_ASEN2;
}

void ADC1_Three_Channel_InSeq2(uint32_t *center, uint32_t *right, uint32_t *left) {
	ADC1_PSSI_R |= ADC_ACTSS_ASEN2; // Initiate SS2
	// ADC1_ISC_R = ADC_ISC_IN2; // Acknowledge interrupt 
	while ((ADC1_RIS_R & ADC_ACTSS_ASEN2) == 0){} // wait for conversion to complete
	
	*center = ADC1_SSFIFO2_R & 0xFFF;
	*right  = ADC1_SSFIFO2_R & 0xFFF;
	*left   = ADC1_SSFIFO2_R & 0xFFF;
	ADC1_ISC_R = ADC_ACTSS_ASEN2;
}


// ================================================
//       TESTER CODE: ADC0 & ADC3Samples 
// ================================================
// Initializes AIN2, AIN9, and AIN8 sampling
// 125k max sampling
// SS2 triggering event: software trigger, busy-wait sampling
// SS2 1st sample source: AIN2 (PE1)
// SS2 2nd sample source: AIN9 (PE4)
// SS2 3rd sample source: AIN8 (PE5)
// SS2 interrupts: enabled after 3rd sample but not promoted to controller
void ADC_Init298(void){
  volatile unsigned long delay;
//  SYSCTL_RCGC0_R |= 0x00010000; // 1) activate ADC0 (legacy code)
  SYSCTL_RCGCADC_R |= 0x00000001; // 1) activate ADC0
  SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R4; // 1) activate clock for Port E
  delay = SYSCTL_RCGCGPIO_R;      // 2) allow time for clock to stabilize
  delay = SYSCTL_RCGCGPIO_R;
  GPIO_PORTE_DIR_R &= ~0x32;      // 3) make PE1, PE4, and PE5 input
  GPIO_PORTE_AFSEL_R |= 0x32;     // 4) enable alternate function on PE1, PE4, and PE5
  GPIO_PORTE_DEN_R &= ~0x32;      // 5) disable digital I/O on PE1, PE4, and PE5
                                  // 5a) configure PE4 as ?? (skip this line because PCTL is for digital only)
  GPIO_PORTE_PCTL_R = GPIO_PORTE_PCTL_R&0xFF00FF0F;
  GPIO_PORTE_AMSEL_R |= 0x32;     // 6) enable analog functionality on PE1, PE4, and PE5
  ADC0_PC_R &= ~0xF;              // 8) clear max sample rate field
  ADC0_PC_R |= 0x1;               //    configure for 125K samples/sec
  ADC0_SSPRI_R = 0x3210;          // 9) Sequencer 3 is lowest priority
  ADC0_ACTSS_R &= ~0x0004;        // 10) disable sample sequencer 2
  ADC0_EMUX_R &= ~0x0F00;         // 11) seq2 is software trigger
  ADC0_SSMUX2_R = 0x0892;         // 12) set channels for SS2
  ADC0_SSCTL2_R = 0x0600;         // 13) no D0 END0 IE0 TS0 D1 END1 IE1 TS1 D2 TS2, yes END2 IE2
  ADC0_IM_R &= ~0x0004;           // 14) disable SS2 interrupts
  ADC0_ACTSS_R |= 0x0004;         // 15) enable sample sequencer 2
}

//------------ADC_In298------------
// Busy-wait Analog to digital conversion
// Input: none
// Output: three 12-bit result of ADC conversions
// Samples AIN8, AIN9, and AIN2
// 125k max sampling
// software trigger, busy-wait sampling
// data returned by reference
// ain2 (PE1) 0 to 4095
// ain9 (PE4) 0 to 4095
// ain8 (PE5) 0 to 4095
void ADC_In298(unsigned long *ain2, unsigned long *ain9, unsigned long *ain8){ // ADC0_SS2_In298
  ADC0_PSSI_R |= 0x0004;            // 1) initiate SS2: 0100
  while((ADC0_RIS_R&0x04)==0){};   // 2) wait for conversion done //3210:8421
  *ain2 = ADC0_SSFIFO2_R&0xFFF;    // 3A) read first result
  *ain9 = ADC0_SSFIFO2_R&0xFFF;    // 3B) read second result
  *ain8 = ADC0_SSFIFO2_R&0xFFF;    // 3C) read third result
  ADC0_ISC_R = 0x0004;             // 4) acknowledge completion
}

