// main.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

// Header files needed for this program
// Include C library header files, microntroller header files, and 
// project module header files. 

/* Set flag for left and right follower
 * When robot gets to the end of the wall, use the flag to
 * determine whether to turn left or right to find wall again.
*/

// function prototypes
#include<stdio.h>
#include <stdint.h>
#include "tm4c123gh6pm.h"

#include "drivers/system_clock.h"
#include "drivers/timers.h"
#include "drivers/gpio.h"
#include "drivers/uart.h"
#include "drivers/pwm.h"
#include "drivers/adc.h"

#include "modules/LED_FSM.h"
#include "modules/IR_Sensor.h"
#include "modules/Motor_Controller.h"

#include "modules/Object_Follower_FSM.h"
#include "modules/Wall_Follower_FSM.h"
#include "modules/PD_Controller.h"

// ===================================
//       UART DEBUGGING FLAGS
// ===================================
// #define OBJECT_FOLLOWER_DEBUG
// #define WALL_FOLLOWER_DEBUG

extern void DisableInterrupts(void);
extern void EnableInterrupts(void);
extern void WaitForInterrupt(void);

extern void GPIOPortF_Handler(void);
extern void Timer3A_Handler(void);
extern void ADC1Seq2_Handler(void);

void Object_Follower(void);    
void Wall_Follower(void);      

FOLLOWER_STATES State = INACTIVE;
adc_readings_t adc_values;

void System_Init(void);
int main(void){	
  System_Init();
  Timer3A_Start();
  while(1){
    LED_State_Control(State);
    switch(State) {
      case INACTIVE:
        // Stay idle, waiting for user input to activate modes
        Stop_Both_Wheels();
        break;
      case ACTIVE_MODE_1:
        // Object_Follower();
        break;
      case ACTIVE_MODE_2:
        Wall_Follower();
        break;
      default:
        State = INACTIVE; // Reset to safe state on invalid state
        break;
    }
  }
}
// ===================================
//      INITIALIZATION FUNCTIONS
// ===================================
void System_Init(void) {
  DisableInterrupts();
  // Timers Init:
  PLL_Init();                         // Initialize PLL to 16 MHz
  PortB_Gptm_Init();
	Timer3A_Init();                      // Initialize Timer3A for periodic interrupts 
  // UART Init:
  UART0_Init();                      // Initialize UART0 for serial communication
  // LED Init:
  PortF_Switch_LED_Init();            // Initialize Port F for switch and LED control
  Activate_SW_Intrpt();               // Activate switch interrupts
  // ADC Init:
	PortE_Sharp_IR_Init();
  ADC1_SharpIR_Seq2_Init();
	// PWM Init:
  PortD_PWM_Init();
  PortB_Direction_Init();
  PWM_M1_Init();
  EnableInterrupts();
}

void GPIOPortF_Handler(void) {
  Simple_Btn_Debounce();
  LED_State_Toggle_Handler(&State); // Note replace with GPIOPortF_Handler()
  SW_Intrpt_Clear();
}

void ADC1Seq2_Handler(void){
  ADC1_ISC_R = ADC_ISC_IN2;   // Acknowledge interrupt
  ReadADCMedianFilter(&adc_values);
}

void Object_Follower(void) {
  // Helper Variables:
  static p_controller_t p = {.setpoint = 2300, .error = 0, .Kp = 5};
  static MotorController_t motor_controller = {.state = IDLE, .speed = {0, 0}};

  Obj_Follower_State_t event = Obj_Follower_Read_Events(adc_values);
  Object_Follower_FSM(&State, event, &motor_controller, &p, adc_values);
  Run_State_Machine(&motor_controller);

  #if defined(OBJECT_FOLLOWER_DEBUG)
    char* event_changes;
    uint8_t object_output[100];
    switch(events) {
      case NO_OBJECT_DETECTED:
        event_changes = "No Object Detected";
        break;
      case FORWARD_BACK:
        event_changes = "Forward Back";
        break;
      case TURN_FACE_LEFT:
        event_changes = "Face Left";
        break;
      case TURN_FACE_RIGHT:
        event_changes = "Face Right";
        break;
      case FORWARD_BACK_PIVOT_LEFT:
        event_changes = "Left Pivot";
        break;
      case FORWARD_BACK_PIVOT_RIGHT:
        event_changes = "Right Pivot";
        break;
      case EMERGENCY_STOP:
        event_changes = "Emergency Stop";
        break;
      default: 
        event_changes = "No Object Detected";
        break;
    }
    sprintf((char*)object_output, "Center %d, Left %d, Right %d, error: %d, speed left: %d, speed right: %d, event: %s\n\r", adc_values.center, adc_values.left, adc_values.right, p.error, motor_controller.speed[0], motor_controller.speed[0], event_changes);
    UART0_OutString(object_output);
    Variable_Delay(2);
  #endif
}

void Wall_Follower(void) {
  static pd_controller_t pd = {.setpoint = 2950, .error = 0, .Kp = 0.2, .Kd = 0.05, .prev_error = 0};
  static MotorController_t motor_controller = {.state = IDLE, .speed = {0, 0}};
  static Wall_Flag_t flag = NOT_SET;

  Wall_Follower_States_t event = Wall_Followe_Read_Events(adc_values, &flag); 
  Wall_Follower_FSM(event, flag, &motor_controller, &pd, adc_values);
  Run_State_Machine(&motor_controller);

  // Debugging:
  #if defined(WALL_FOLLOWER_DEBUG)
    uint8_t fallower_output[150];
    char* state_str;
    char* event_str;
    switch(motor_controller.state) {
      case FORWARD:
        state_str = "FORWARD";
        break;
      case LEFT:
        state_str = "LEFT";
        break;
      case RIGHT:
        state_str = "RIGHT";
        break;
      default:
        state_str = "IDLE";
        break;
    }

    switch(event) {
      case NO_WALL_FOUND:
        event_str = "No Wall Found";
        break;
      case WALL_FOUND:
        event_str = "Follow Wall";
        break;
      case TURN:
        event_str = "Turn";
        break;
      case U_TURN:
        event_str = "U Turn";
        break;
      default:
        event_str = "No Wall Found";
        break;
    }

    sprintf((char*)fallower_output, "Center %d, Left %d, Right, %d, error: %d, Left Speed: %d, Right Speed: %d, Direction: %s, Events: %s\n\r", adc_values.center, adc_values.left, adc_values.right, pd.error, motor_controller.speed[0], motor_controller.speed[1], state_str, event_str); 
    // sprintf((char*)fallower_output, "Center %d, Left %d, Right, %d, error: %d, Left Speed: %d, Right Speed: %d, Direction: %s, Events: %s, Ticks: %d\n\r", adc_values.center, adc_values.left, adc_values.right, pd.error, motor_controller.speed[0], motor_controller.speed[1], state_str, event_str, turn_ticks); 
    UART0_OutString(fallower_output);
    Variable_Delay(2);
  #endif
  /*
  if(adc_values.center < WALL_FOUND_MAX && wall_follower.fsm_state == NO_WALL_FOUND) {
    if(wall_state == LEFT_WALL) {
      if(turn_ticks != 2) {
        direction_change = FORWARD;
        turn_ticks++;
      } else {
        direction_change = LEFT;
				error = setpoint - adc_values.left; 
        turn_ticks = 0;
        left_speed = BASE_SPEED + (0.15*error);
        right_speed = BASE_SPEED - (0.25*error);
      }
    } else if(wall_state == RIGHT_WALL) {
      if(turn_ticks != 2) {
        direction_change = FORWARD;
        turn_ticks++;
      } else {
        direction_change = RIGHT;
				error = setpoint - adc_values.right; 
        turn_ticks = 0;
        left_speed = BASE_SPEED + (0.25*error);
        right_speed = BASE_SPEED - (0.15*error);
      }
    }
  } else if(adc_values.center < WALL_FOUND_MAX && wall_follower.fsm_state == WALL_FOUND) {
    direction_change = FORWARD;
    if(wall_state == LEFT_WALL) { 
      error = setpoint - adc_values.left; 
        left_speed = BASE_SPEED + (Kp*error);
        right_speed = BASE_SPEED - (Kp*error);
    }
    if(wall_state == RIGHT_WALL) { 
      error = setpoint - adc_values.right; 
      left_speed = BASE_SPEED - (Kp*error);
      right_speed = BASE_SPEED + (Kp*error);
    }

    Start_Both_Wheels();
  } else if (adc_values.center > WALL_FOUND_MAX) {
    if(wall_state == LEFT_WALL) { 
      direction_change = RIGHT;
      left_speed = 2000;
      right_speed = 4000;
    } 
    if(wall_state == RIGHT_WALL) { 
      direction_change = LEFT;
      left_speed = 4000;
      right_speed = 2000;
    }
    Start_Both_Wheels();
  }
  #if defined(WALL_FOLLOWER_DEBUG)
    uint8_t fallower_output[100];
    char* str;
    switch(direction_change) {
      case FORWARD:
        str = "FORWARD";
        break;
      case BACKWARD:
        str = "BACKWARD";
        break;
      case LEFT:
        str = "LEFT";
        break;
      case RIGHT:
        str = "RIGHT";
        break;
      default:
        str = "IDLE";
        break;
    }

    motor_controller = (MotorController_t){direction_change, {left_speed, right_speed}};
    Run_State_Machine(&motor_controller);
    sprintf((char*)fallower_output, "Center %d, Left %d, error: %d, Left Speed: %d, Right Speed: %d, Wall Detected: %d, direction: %s, turn ticks: %d\n\r", adc_values.center, adc_values.left, error, left_speed, right_speed, wall_detected, str, turn_ticks); 
    UART0_OutString(fallower_output);
    Variable_Delay(2);
  #endif
  */
}