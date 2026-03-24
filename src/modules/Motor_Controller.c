// Motor_Controller.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// Motor_Controller.c implements the motor control logic for the different directions that we want to test for the DIRECTION_CONTROLLER module
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#include "Motor_Controller.h"
#include "../tm4c123gh6pm.h"
#include "../drivers/timers.h"
#include "../drivers/gpio.h"
#include "../drivers/pwm.h"

void PortB_Direction_Init(void) {
	SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R1; // activate Port B clock
	while ((SYSCTL_RCGCGPIO_R & SYSCTL_RCGCGPIO_R1) != SYSCTL_RCGCGPIO_R1); // wait for the clock to be ready	
	GPIO_PORTB_AMSEL_R &= ~GPIO_PORTB_PIN_EN; // disable analog function on PB0, PB1
	GPIO_PORTB_PCTL_R &= ~0x000000FF;  // clear PCTL bits for PB0, PB1
	GPIO_PORTB_DIR_R |= GPIO_PORTB_PIN_EN; // set PB0, PB1 as output
	GPIO_PORTB_AFSEL_R &= ~GPIO_PORTB_PIN_EN; // disable alt funct on PB0, PB1
	GPIO_PORTB_DEN_R |= GPIO_PORTB_PIN_EN; // enable digital I/O on PB0, PB1
}

void Run_State_Machine(const MotorController_t* motor_controller) {
	// This function will implement the logic to run the motor based on the state and speed
	// For example, it can set the direction and speed of the motor using the provided values
	DIRECTION = motor_controller->state; // Set the direction based on the state
	Set_Left_Speed(motor_controller->speed[0]); // Set left wheel speed
	Set_Right_Speed(motor_controller->speed[1]); // Set right wheel speed
}
