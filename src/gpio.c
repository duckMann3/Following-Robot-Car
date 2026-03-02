// gpio.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#include "gpio.h"
#include "tm4c123gh6pm.h"
//=========================================
//        PORTF REGISTER MASKS & VALUES 
//=========================================
#define GPIO_PORTF_UNLOCK      0x4C4F434B
/* PortF Pin Mask (PF4-0):
 * 00GFE_DCBA
 * 7654_3210
 * 0000_0000
 * 0001_1111
 * MASK: 0x1F
  
 * Input Switch (PF4 & 0): 0x11 
 * Output LEDs  (PF3-1):   0x0E
 */
#define GPIO_PORTF_PIN_EN       0x1F
#define GPIO_PORTF_SWITCH_PINS  0x11
#define GPIO_PORTF_LED_PINS     0x0E
#define GPIO_PORTF_CLR_PCTL     0x000FFFFF



void PortF_Init(void) {
    /* PortF Initialization for Switch 1, Switch 2, & RGB LEDs
    - SW1: PF4       (input)
    - SW2: PF0       (input)
    - RED LED: PF1   (output)
    - BLUE LED: PF2  (output)
    - GREEN LED: PF3 (output)
    */
    SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R5;
    while((SYSCTL_RCGCGPIO_R&SYSCTL_RCGCGPIO_R5) != SYSCTL_RCGCGPIO_R5) {}

    GPIO_PORTF_LOCK_R  =   GPIO_PORTF_UNLOCK;       // Unlock PortF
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

// PC4 and PC5 control the directions of the two motors PC4: L/DIR, PC5: R/DIR
void PortC_Init(void) {
	SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R2; // activate Port C clock
	while ((SYSCTL_RCGCGPIO_R & SYSCTL_RCGCGPIO_R2) != SYSCTL_RCGCGPIO_R5){} // wait for the clock to be ready 
	
	GPIO_PORTC_DEN_R |= PC4_PC5_EN; // enable digital pins on PC4, PC5
	GPIO_PORTC_PCTL_R &= ~GPIO_PORTC_PCTL_VALUE; // GPIO clear bit PCTL
	GPIO_PORTC_AMSEL_R &= ~PC4_PC5_EN; // disable analog function
	GPIO_PORTC_AFSEL_R &= ~PC4_PC5_EN; // disable alternate function
	GPIO_PORTC_DIR_R |= PC4_PC5_EN; // enable PC4, PC5 as output
}