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
#include "modules/P_Controller.h"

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

volatile int32_t left_speed = 0, right_speed = 0, speed_diff = 0;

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
        Object_Follower();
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
  ReadADCMedianFilter_Test(&adc_values);
}

void Object_Follower(void) {
  // Helper Variables:
  static ObjectState_t object_state = OBJECT_OUT_OF_RANGE; // Keep track of Object within Range
  static direction_t direction_change = IDLE;
  static uint32_t ticks = 0;                               // Keep track of passage of time
  MotorController_t motor_controller;
  uint8_t object_output[100];                              // For debugging
  real_t Kp = 2.75; // Proportional gain for simple P controller (to be tuned)
  // Measurement & Control Variables:
  uint32_t speed_test = 0;
  int32_t error = 0, error_left = 0, error_right = 0;
  uint32_t setpoint = (SET_POINT_THRESHOLD_MAX + SET_POINT_THRESHOLD_MIN)/2;    // Target distance for following (20 cm)
  Detect_Object_State(&State, adc_values, &object_state, &ticks);               // Object In Range Logic

  switch(object_state) {
    case OBJECT_IN_RANGE:
      Start_Both_Wheels();
      error = setpoint - adc_values.center;
      if (error < 0) { // If error < 0, objecct is too close: Move Backward
        error = error*ERR_NORM;
        direction_change = BACKWARD;
        speed_test = (Kp/2)*error; // Reduce speed when too close for smoother control

      } else {         // If error > 0, object is too far: Move Forward
        direction_change = FORWARD; 
        speed_test = Kp*error;
        if(adc_values.left > adc_values.right && adc_values.left > DETECT_ON_THRESHOLD_MIN) {
          direction_change = LEFT;
          error_left = setpoint - adc_values.left;
          error_left = error_left*ERR_NORM;
          speed_test = Kp*error_left;
        }
        
        if(adc_values.right > adc_values.left && adc_values.right > DETECT_ON_THRESHOLD_MIN) {
          direction_change = RIGHT;
          error_right = setpoint - adc_values.right;
          error_right = error_right*ERR_NORM;
          speed_test = Kp*error_right;
        } 
      }
      motor_controller = (MotorController_t){direction_change, {speed_test, speed_test}};
      Run_State_Machine(&motor_controller);
      break;
    case OBJECT_OUT_OF_RANGE:
      Stop_Both_Wheels();
      break;
    default:
      Stop_Both_Wheels();
      break;
  }
  sprintf((char*)object_output, "Center %d, Left %d, Right %d, error: %d, error_left: %d, speed test: %d\n\r", adc_values.center, adc_values.left, adc_values.right, error, error_left, speed_test);
  UART0_OutString(object_output);
  Variable_Delay(2);
}


void Wall_Follower(void) {
  MotorController_t motor_controller;
  static uint8_t set_flag = 0;
  static uint8_t wall_detected = 0;
  static Wall_Follower_State_t wall_state = NONE;
  static uint16_t turn_ticks = 0;
  direction_t direction_change = IDLE;
  int32_t error = 0;
  int32_t error_left = 0, error_right = 0;
  real_t Kp = 0.25;
  uint32_t setpoint = 2500;// 3150; // Target distance from wall (to be tuned)
  uint8_t fallower_output[100];                              // For debugging
  char* str;

  // Set Flag ONCE:
  if((adc_values.left > WALL_FOLLOW_SIDE_THRESHOLD_MIN 
      && adc_values.left < WALL_FOLLOW_SIDE_THRESHOLD_MAX)) {
    if(!set_flag) { 
      wall_state = LEFT_WALL;
      wall_detected = 1;
      set_flag = 1;
    }
    wall_detected = 1;
  } else if((adc_values.right > WALL_FOLLOW_SIDE_THRESHOLD_MIN 
      && adc_values.right < WALL_FOLLOW_SIDE_THRESHOLD_MAX)) {
    if(!set_flag) { 
      wall_state = RIGHT_WALL;
      wall_detected = 1;
      set_flag = 1;
    }
    wall_detected = 1;
  } else if (!set_flag) {
    wall_state = NONE;
    Stop_Both_Wheels();
    wall_detected = 0; 
  } else {
    wall_detected = 0; 
  }

  if(adc_values.center < WALL_FOUND_MAX && !wall_detected) {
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
  } else if(adc_values.center < WALL_FOUND_MAX && wall_detected) {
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
    // error = 800 - adc_values.center; 
    if(wall_state == LEFT_WALL) { 
      direction_change = RIGHT;
      // left_speed = BASE_SPEED + (0.25*error);
      // right_speed = BASE_SPEED - (0.25*error);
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
}