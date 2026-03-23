// qei.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#include "qei.h"

#define GPIO_PORTD_PHASE_A0B0  0x000000C8 // Pins PD3, PD6, PD7
#define GPIO_PORTC_PHASE_A1B1  0x00000070 // Pins PC4, PC5, PC6

void QEI0_PortD_Init(void) {
    /* PortD Initialization for QEI Module 0, Index: PD3
     * Index: PD3,
     * Phase A: PD6
     * Phase B: PD7
     */
	SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R3; // Activate System Clock Port D
	while((SYSCTL_RCGCGPIO_R & SYSCTL_RCGCGPIO_R3) == 0) {}
	
	GPIO_PORTD_LOCK_R   =  GPIO_LOCK_KEY;            // Unlock PortD
	GPIO_PORTD_CR_R	   |=  GPIO_PORTD_PHASE_A0B0; // Allow Changes to PD3, PD6, PD7
	GPIO_PORTD_AMSEL_R &= ~GPIO_PORTD_PHASE_A0B0; // Disable Analog
	GPIO_PORTD_AFSEL_R |=  GPIO_PORTD_PHASE_A0B0; // Enable Alternate Function
	GPIO_PORTD_DEN_R   |=  GPIO_PORTD_PHASE_A0B0; // Set Digital Enable
	GPIO_PORTD_DIR_R   &= ~GPIO_PORTD_PHASE_A0B0; // Set as Input
	GPIO_PORTD_PUR_R   |=  GPIO_PORTD_PHASE_A0B0; // Enable Pull-Up Resistors
	// Set PCTL to QE1 (Function 6):
	GPIO_PORTD_PCTL_R  =  (GPIO_PORTD_PCTL_R & 0x00FF0FFF) | 0x66006000;
}

void QEI1_PortC_Init(void) {
    /* PortC Initialization for QEI Module 1, Index: PC4
     * Index: PC4,
     * Phase A: PC5
     * Phase B: PC6
     */
	SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R2; // Activate System Clock Port C
	while((SYSCTL_RCGCGPIO_R & SYSCTL_RCGCGPIO_R2) == 0) {}

	GPIO_PORTC_LOCK_R  =   GPIO_LOCK_KEY;            // Unlock PortC
	GPIO_PORTC_CR_R    |=  GPIO_PORTC_PHASE_A1B1;  // Allow Changes to PC4-6
	GPIO_PORTC_AMSEL_R &= ~GPIO_PORTC_PHASE_A1B1; // Disable Analog
	GPIO_PORTC_AFSEL_R |=  GPIO_PORTC_PHASE_A1B1;  // Enable Alternate Function
	GPIO_PORTC_DEN_R   |=  GPIO_PORTC_PHASE_A1B1;  // Set Digital Enable
	GPIO_PORTC_DIR_R   &= ~GPIO_PORTC_PHASE_A1B1;  // Set as Input
	// Set PCTL to QE1 (Function 6):
	GPIO_PORTC_PCTL_R  =  (GPIO_PORTC_PCTL_R & 0xFF00FFFF) | 0x06660000;
}

void QEIM0_Motor_1_Init(void) {
    SYSCTL_RCGCQEI_R |= SYSCTL_RCGCQEI_R0; // Activate QEI Module 0
    while((SYSCTL_RCGCQEI_R & SYSCTL_RCGCQEI_R0) == 0) {}

	QEI0_CTL_R &= ~QEI_CTL_ENABLE; // Disable QEI0 before configuration
	QEI0_MAXPOS_R = 0xFFFFFFFF;    // Set maximum position (resolution)
	QEI0_POS_R = 0; 			   // Initialize position to 0
	
	QEI0_CTL_R |= QEI_CTL_VELEN;    // Enable velocity capture	
	QEI0_CTL_R |= QEI_CTL_VELDIV_1; // Set velocity predivider to 1 (capture every edge) (Leave it this way for now!!!) 	

	QEI0_CTL_R |= QEI_CTL_FILTEN;  // Enable digital filter
	QEI0_CTL_R &= ~QEI_CTL_SIGMODE;
	QEI0_LOAD_R = 4000000 - 1;
	// QEI0_CTL_R |= QEI_CTL_SIGMODE; // Set signal mode (quadrature)
	QEI0_CTL_R |= QEI_CTL_ENABLE;  // Enable QEI
}

void QEIM1_Motor_2_Init(void) {
    SYSCTL_RCGCQEI_R |= SYSCTL_RCGCQEI_R1; // Activate QEI Module 1
    while((SYSCTL_RCGCQEI_R & SYSCTL_RCGCQEI_R1) == 0) {}

	QEI1_CTL_R &= ~QEI_CTL_ENABLE; // Disable QEI1 before configuration
	QEI1_MAXPOS_R = 0xFFFFFFFF;    // Set maximum position (resolution)
	QEI1_POS_R = 0; 			   // Initialize position to 0
	
	QEI1_CTL_R |= QEI_CTL_VELEN;    // Enable velocity capture	
	QEI1_CTL_R |= QEI_CTL_VELDIV_1; // Set velocity predivider to 1 (capture every edge) (Leave it this way for now!!!) 	

	QEI1_CTL_R |= QEI_CTL_FILTEN;  // Enable digital filter
	QEI1_CTL_R &= ~QEI_CTL_SIGMODE;
	QEI1_LOAD_R = 4000000 - 1;
	// QEI1_CTL_R |= QEI_CTL_SIGMODE; // Set signal mode (quadrature)
	QEI1_CTL_R |= QEI_CTL_ENABLE;  // Enable QEI
}

void QEI0_Direction_Control(void) {
	QEI0_CTL_R ^= QEI_CTL_SWAP; // 0x00000002 Swap Signals
}

void QEI1_Direction_Control(void) {
	QEI1_CTL_R ^= QEI_CTL_SWAP; // 0x00000002 Swap Signals
}

uint32_t QEI0_Get_Speed(void) {
	return QEI0_SPEED_R; // & QEI_SPEED_M; // Current Speed Integer Value
}

uint32_t QEI1_Get_Speed(void) {
	return QEI1_SPEED_R; // & QEI_SPEED_M; // Current Speed Integer Value
}

uint8_t QEI0_Get_Direction(void) {
	return (QEI0_STAT_R & QEI_STAT_DIRECTION) ? 1 : 0; // Return 1 for forward, 0 for reverse
}

uint8_t QEI1_Get_Direction(void) {
	return (QEI1_STAT_R & QEI_STAT_DIRECTION) ? 1 : 0;
}

uint32_t QEI0_Get_Position(void) {
	return QEI0_POS_R; // & QEI_POS_M; // Current Position Integer Value
}

uint32_t QEI1_Get_Position(void) {
	return QEI1_POS_R; // Current Position Integer Value
}

// bool QEI0_Get_Position(void) {
// 	// But what is QEI_POS_S????
// 	return (QEI0_MAXPOS_R & QEI_MAXPOS_M); // Current Position Integer Value
// }
// 
// bool QEI1_Get_Position(void) {
// 	// But what is QEI_POS_S????
// 	return (QEI1_MAXPOS_R & QEI_MAXPOS_M); // Current Position Integer Value
// }

