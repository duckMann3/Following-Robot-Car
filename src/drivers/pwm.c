// pwm.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#include "../tm4c123gh6pm.h"
#include "pwm.h"

void PortD_PWM_Init() {
	SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R3; // activate Port D clock
	while ((SYSCTL_RCGCGPIO_R & SYSCTL_RCGCGPIO_R3) != SYSCTL_RCGCGPIO_R3) {} // wait for the clock to be ready

    GPIO_PORTD_LOCK_R  = GPIO_LOCK_KEY;       // Unlock PortD
	GPIO_PORTD_CR_R |=   GPIO_PORTD_PIN_EN;   // Allow changes to PD0, PD1      
	GPIO_PORTD_DR8R_R |= GPIO_PORTD_PIN_EN; // enable 8 mA drive on PD1, PD0

	GPIO_PORTD_DEN_R |= GPIO_PORTD_PIN_EN; // enable digital I/O on PD1, PD0
	GPIO_PORTD_DIR_R |= GPIO_PORTD_PIN_EN; // set PD1, PD0 as output
	GPIO_PORTD_DR8R_R |= GPIO_PORTD_PIN_EN;    // enable 8 mA drive on PD0,1

	GPIO_PORTD_AMSEL_R &= ~GPIO_PORTD_PIN_EN; // disable analog functionality on PB6	

	GPIO_PORTD_AFSEL_R |= GPIO_PORTD_PIN_EN; // enable alternative function on PD0 & PD1

	GPIO_PORTD_PCTL_R &= ~GPIO_PORTD_AFSEL_VALUE; // configure PD0 as PWM1
	GPIO_PORTD_PCTL_R |= (GPIO_PCTL_PD0_M1PWM0 | GPIO_PCTL_PD1_M1PWM1); // enable M1PWM0 & M1PWM1
}

void PWM_M1_Init(void) {
    /* PortD Initialization for PWM Modules
    Module 1
    - PD0: M1PWM0 (output) (Generator 0)
    - PD1: M1PWM1 (output) (Generator 1)
    */
	SYSCTL_RCGCPWM_R |= PWM_ENABLE_PWM1EN; // activate PWM1
	while((SYSCTL_RCGCPWM_R & PWM_ENABLE_PWM1EN) != PWM_ENABLE_PWM1EN) {}	

	SYSCTL_RCC_R |= SYSCTL_RCC_USEPWMDIV;  // Activate PWM1	
	SYSCTL_RCC_R &= ~SYSCTL_RCC_PWMDIV_M;  // clear PWM divider field
	SYSCTL_RCC_R |=  SYSCTL_RCC_PWMDIV_2; // set PWM divider to 2

	// Disable PWM generators before configuration
	PWM1_0_CTL_R = 0; 
	
	PWM1_0_GENA_R = PWM_1_GENA_ACTCMPAD_ONE | PWM_1_GENA_ACTLOAD_ZERO; // PD0: low on LOAD, high on CMPA down
	PWM1_0_GENB_R = PWM_1_GENB_ACTCMPBD_ONE | PWM_1_GENB_ACTLOAD_ZERO; // PD1: low on LOAD, high on CMPA down

	PWM1_0_LOAD_R = PERIOD - 1;
	
	// PWM1_0_CTL_R |= PWM_ENABLE_PWM1EN; 	// start PWM1 // CHECK THIS ENABLE
	PWM1_0_CTL_R |= 0x00000001; 	// start PWM1 // CHECK THIS ENABLE
}

void Start_Left(void) {
	PWM1_ENABLE_R |= PWM_ENABLE_PWM0EN; // Enable M1PWM0
}

void Stop_Left(void) {
	PWM1_ENABLE_R &= ~PWM_ENABLE_PWM0EN; // Disable M1PWM0
}

void Start_Right(void) {
	PWM1_ENABLE_R |= PWM_ENABLE_PWM1EN; // Enable M1PWM1
}

void Stop_Right(void) {
	PWM1_ENABLE_R &= ~PWM_ENABLE_PWM1EN; // Disable M1PWM1
}

void Start_Both_Wheels(void) {
	Start_Left();
	Start_Right();
}

void Stop_Both_Wheels(void) {
	Stop_Left();
	Stop_Right();
}

void Set_Left_Speed(uint16_t duty){
  PWM1_0_CMPA_R = duty - 1;             // 6) count value when output rises
}
// Set duty cycle for Right Wheel: PB7
void Set_Right_Speed(uint16_t duty){
  PWM1_0_CMPB_R = duty - 1;             // 6) count value when output rises
}