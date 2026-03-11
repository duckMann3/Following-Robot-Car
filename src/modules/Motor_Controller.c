// Motor_Controller.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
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

void Romi_Chassis_Test_1(void) {
	MotorController_t motor_controller;

	LED = GREEN;
    Start_Both_Wheels();
	motor_controller = (MotorController_t){FORWARD, {SPEED_35, SPEED_35}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(5);

	LED = BLUE;
	motor_controller = (MotorController_t){IDLE, {STOP, STOP}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(5);

	LED = YELLOW;
	motor_controller = (MotorController_t){FORWARD, {SPEED_60, SPEED_60}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(5);
	Stop_Both_Wheels();
}

void PWM_Test_Speed_Changer(void) {
	MotorController_t motor_controller;

	LED = GREEN;
	Start_Both_Wheels();
	motor_controller = (MotorController_t){FORWARD, {SPEED_35, SPEED_35}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(10);

	motor_controller = (MotorController_t){FORWARD, {SPEED_35, SPEED_35}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(10);

	motor_controller = (MotorController_t){FORWARD, {SPEED_60, SPEED_60}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(10);
	
	motor_controller = (MotorController_t){FORWARD, {SPEED_35, SPEED_35}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(5);

	Stop_Both_Wheels();
}

void Wall_Finder_With_Toggle(uint32_t ir_value) {
	MotorController_t motor_controller;
	if(ir_value < 500) {
		LED = GREEN;
		motor_controller = (MotorController_t){FORWARD, {SPEED_98, SPEED_98}};
	} else if(ir_value < 700) {
		motor_controller = (MotorController_t){FORWARD, {SPEED_80, SPEED_80}};
		LED = BLUE;
	} else if (ir_value < 1500) {
		motor_controller = (MotorController_t){FORWARD, {SPEED_60, SPEED_60}};
		LED = YELLOW;
	} else if (ir_value < 3000) {
		motor_controller = (MotorController_t){FORWARD, {SPEED_35, SPEED_35}};
		LED = RED;  
	} else {
		LED = OFF;  
		Stop_Both_Wheels();
	}
	Variable_Delay(5);
	Run_State_Machine(&motor_controller);
}