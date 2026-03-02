// pwm.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#include "tm4c123gh6pm.h"
#include <stdint.h>
#include "pwm.h"

//=========================================
//        PORTD REGISTER MASKS & VALUES 
//=========================================
void PortD_Init(void) {
    /* PortD Initialization for PWM Modules
    Module 1
    - PD0: M1PWM0 (output)
    - PD1: M1PWM1 (output)
    */
	
	SYSCTL_RCGCPWM |= PWM_ENABLE_PWM1EN; // activate PWM1
	
	SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R3; // activate Port D clock
	while ((SYSCTL_RCGCGPIO_R & SYSCTL_RCGCGPIO_R3) != SYSCTL_RCGCGPIO_R3); // wait for the clock to be ready
  GPIO_PORTD_AFSEL_R PD0_PD1_EN; // enable alternative function on PD0 & PD1
	GPIO_PORTD_PCTL_R &= ~GPIO_PORTD_AFSEL_VALUE; // configure PD0 as PWM1
	GPIO_PORTD_PCTL_R |= (GPIO_PCTL_PD0_M1PWM0 | GPIO_PCTL_PD1_M1PWM1); // enable M1PWM0 & M1PWM1
  GPIO_PORTD_AMSEL_R &= PD0_PD1_EN; // disable analog functionality on PB6	
	GPIO_PORTD_DEN_R |= PD0_PD1_EN; // enable digital I/O on PD1, PD0
	GPIO_PORTD_DR8R_R |= PD0_PD1_EN; // enable 8 mA drive on PD1, PD0
	
	SYSCTL_RCC_R &= ~SYSCTL_RCC_USEPWMDIV; // do not use PWM divider, PWM Clock = System Clock = 16Mhz
	PWM1_CTL_R = 0 // 4) reloading down-counting mode
	
	PWM1_0_GENA_R = PWM_1_GENA_ACTCMPAD_ONE | PWM_1_GENA_ACTCMPAD_ZERO; // PD0: low on LOAD, high on CMPA down
	PWM1_0_GENB_R = PWM_1_GENB_ACTCMPBD_ONE | PWM_1_GENA_ACTCMPAD_ZERO; // PD1: low on LOAD, high on CMPA down
	PWM1_0_LOAD_R = PERIOD - 1;
	
	PWM0_CTL_R |= PWM_ENABLE_PWM1EN; // start PWM1
}

