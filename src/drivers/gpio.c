// gpio.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#include <stdint.h>
#include "gpio.h"
#include "timers.h"
#include "../tm4c123gh6pm.h"

void PortF_Switch_LED_Init(void) {
    /* PortF Initialization for Switch 1, Switch 2, & RGB LEDs
        - SW1: PF4       (input)
        - SW2: PF0       (input)
        - RED LED: PF1   (output)
        - BLUE LED: PF2  (output)
        - GREEN LED: PF3 (output)
    */
    SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R5;
    while((SYSCTL_RCGCGPIO_R&SYSCTL_RCGCGPIO_R5) != SYSCTL_RCGCGPIO_R5) {}

    GPIO_PORTF_LOCK_R  =   GPIO_LOCK_KEY;       // Unlock PortF
    GPIO_PORTF_CR_R   |=   GPIO_PORTF_PIN_EN;       // 
    GPIO_PORTF_AMSEL_R &= ~GPIO_PORTF_PIN_EN;       // Disable analog function on PF4-0
    GPIO_PORTF_PCTL_R  &= ~GPIO_PORTF_CLR_PCTL;    // Clear PCTL bits for PF4-0
    // IMPORTANT: Switch & LED GPIO Masking
    GPIO_PORTF_DIR_R   &= ~GPIO_PORTF_SWITCH_PINS;   // PF4, PF0 input
    GPIO_PORTF_DIR_R   |=  GPIO_PORTF_LED_PINS;      // PF3, PF2, PF1 output

    GPIO_PORTF_AFSEL_R &= ~GPIO_PORTF_PIN_EN;       // Disable alt funct on PF4-0
    GPIO_PORTF_PUR_R   |=  GPIO_PORTF_SWITCH_PINS;     // Enable pull-up resistors on PF4, PF0
    GPIO_PORTF_DEN_R   |=  GPIO_PORTF_PIN_EN;       // Enable digital I/O on PF4-0
}

void Activate_SW_Intrpt(void) {
    /* PortF Interrupt Initialization for SW1
        - SW1: PF4 (falling edge)
        - SW2: PF0 (falling edge)
     */
    // Configure GPIO PortF interrupt for PF4 & PF0 (SW1 & SW2):
    GPIO_PORTF_IS_R  &= ~(SW1_MASK | SW2_MASK);          // Port Edge-sensitive
    GPIO_PORTF_IBE_R &= ~(SW1_MASK | SW2_MASK);          // Not both edges
    GPIO_PORTF_IEV_R &= ~(SW1_MASK | SW2_MASK);          // Falling edge event
    GPIO_PORTF_ICR_R |=  (SW1_MASK | SW2_MASK);          // Clear interrupt
    GPIO_PORTF_IM_R  |=  (SW1_MASK | SW2_MASK);          // Arm interrupt

    // Configure GPIO PortF interrupt in NVIC:
    NVIC_PRI7_R = (NVIC_PRI7_R & SW1_INTERRUPT_MASK_BITS) | SW1_INTERRUPT_PRIORITY_2; // Priority 2
    NVIC_EN0_R |= PORTF_INTERRUPT_IRQ;        // Enable IRQ 30 in NVIC

    NVIC_PRI7_R = (NVIC_PRI7_R & SW2_INTERRUPT_MASK_BITS) | SW2_INTERRUPT_PRIORITY_3; // Priority 3
    NVIC_EN0_R |= PORTF_INTERRUPT_IRQ;        // Enable IRQ 30 in NVIC
}

void SW_Intrpt_Clear(void) {
    GPIO_PORTF_ICR_R = (SW1_MASK | SW2_MASK);         // PORTF: Acknowledge Interrupt Flag
}

uint16_t SW1_Is_Pressed(void) {
    return (GPIO_PORTF_RIS_R & SW1_MASK);
}

uint16_t SW2_Is_Pressed(void) {
    return (GPIO_PORTF_RIS_R & SW2_MASK);
}

void PortC_Direction_Pins_Init(void) {
    /* PortC Initialization for Motor Direction Control
        - PC4: Left/DIR (output)
        - PC5: Right/DIR (output)
     */ 
	SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R2; // activate Port C clock
	while ((SYSCTL_RCGCGPIO_R & SYSCTL_RCGCGPIO_R2) != SYSCTL_RCGCGPIO_R5){} // wait for the clock to be ready 
	
	GPIO_PORTC_DEN_R |= PC4_PC5_EN; // enable digital pins on PC4, PC5
	GPIO_PORTC_PCTL_R &= ~GPIO_PORTC_PCTL_VALUE; // GPIO clear bit PCTL
	GPIO_PORTC_AMSEL_R &= ~PC4_PC5_EN; // disable analog function
	GPIO_PORTC_AFSEL_R &= ~PC4_PC5_EN; // disable alternate function
	GPIO_PORTC_DIR_R |= PC4_PC5_EN; // enable PC4, PC5 as output
}