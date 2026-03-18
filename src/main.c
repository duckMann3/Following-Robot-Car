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
#include "drivers/qei.h"

#include "modules/LED_FSM.h"
#include "modules/IR_Sensor.h"
#include "modules/Motor_Controller.h"
#include "modules/PID_Controller.h"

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

PID_Controller_t left_speed_pid;
PID_Controller_t right_speed_pid;
PID_Controller_t distance_control_pid;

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
  // Initialize PID Controllers:
  // left_speed_pid       = (PID_Controller_t){0.08, 0.0, 0.0, TS_SEC, -80.0, 80.0, -20.0, 20.0};
  // right_speed_pid      = (PID_Controller_t){18.0, 10.0, 0.0, TS_SEC, -3000.0, 3000.0, -1000.0, 1000.0};
  // distance_control_pid = (PID_Controller_t){18.0, 10.0, 0.0, TS_SEC, -3000.0, 3000.0, -1000.0, 1000.0};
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
  static direction_t   direction_change = IDLE;
  static uint32_t ticks = 0;                               // Keep track of passage of time
  // output_string object_output;                          // For debugging
  uint8_t object_output[100];                              // For debugging
  real_t Kp = 5; // Proportional gain for simple P controller (to be tuned)
  // Measurement & Control Variables:
  MotorController_t motor_controller;
  uint32_t speed_test = 0;
  int32_t error = 0, error_turn = 0; 
  int32_t error_left = 0;
  int32_t error_right = 0;
  uint32_t setpoint = (SET_POINT_THRESHOLD_MAX + SET_POINT_THRESHOLD_MIN)/2;            // Target distance for following (20 cm)
  // Object In Range Logic:
  Detect_Object_State(&State, adc_values, &object_state, &ticks); 

  uint8_t in_range; 
  switch(object_state) {
    case OBJECT_IN_RANGE:
      Start_Both_Wheels();
      error = setpoint - adc_values.center;
      in_range = 1;
      
      /*
      else if(adc_values.left > adc_values.right && adc_values.left > DETECT_ON_THRESHOLD_MIN) {
        direction_change = RIGHT;
        speed_test = adc_values.right - adc_values.center;
        motor_controller = (MotorController_t){RIGHT, {speed_test, speed_test}};
        Run_State_Machine(&motor_controller);
      }
      */

      if (error < 0) { // If error < 0, objecct is too close: Move Backward
        int32_t error_norm = error * -1;
        direction_change = BACKWARD;
        speed_test = Kp*error_norm*0.25;

      } else {         // If error > 0, object is too far: Move Forward
        direction_change = FORWARD; 
        speed_test = Kp*error;
        if(adc_values.left > adc_values.right && adc_values.left > DETECT_ON_THRESHOLD_MIN) {
          direction_change = LEFT;
          error_left = setpoint - adc_values.left;
          error_left = error_left * -1;
          speed_test = Kp*error_left*0.50;
        }
        
        if(adc_values.right > adc_values.left && adc_values.right > DETECT_ON_THRESHOLD_MIN) {
          direction_change = RIGHT;
          error_right = setpoint - adc_values.right;
          error_right = error_right * -1;
          speed_test = Kp*error_right*0.50;
        } 
      }
      motor_controller = (MotorController_t){direction_change, {speed_test, speed_test}};
      Run_State_Machine(&motor_controller);
      break;
    case OBJECT_OUT_OF_RANGE:
      Stop_Both_Wheels();
      in_range = 0;
      break;
    default:
      Stop_Both_Wheels();
      in_range = 0;
      break;
  }
  sprintf((char*)object_output, "Center %d, Left %d, Right %d, In Range:%d, error: %d, error_left: %d, speed test: %d\n\r", adc_values.center, adc_values.left, adc_values.right, in_range, error, error_left, speed_test);
  UART0_OutString(object_output);
  Variable_Delay(2);
}

void Wall_Follower(void) {
  Wall_Follower_State_t wall_state = NONE;
  if(adc_values.left > WALL_FOLLOW_SIDE_THRESHOLD_MAX && adc_values.left < WALL_FOLLOW_SIDE_THRESHOLD_MAX) {
    wall_state = LEFT_WALL;
  } else if(adc_values.right > WALL_FOLLOW_SIDE_THRESHOLD_MAX && adc_values.right < WALL_FOLLOW_SIDE_THRESHOLD_MAX) {
    wall_state = RIGHT_WALL;
  } else {
    wall_state = NONE; 
    State = INACTIVE; // If no wall is detected, stop and reset to inactive state
  }
  /*
    if(adc_values.center < DETECT_ON_THRESHOLD_MAX) { // If NO object is close to center sensor, move forward
      MotorController_t motor_controller = {FORWARD, {SPEED_60, SPEED_60}};
      Run_State_Machine(&motor_controller);
    } else if (adc_values.center > DETECT_ON_THRESHOLD_MAX) { // If object is close to center sensor, turn left
      MotorController_t motor_controller = {FORWARD, {STOP, SPEED_60}};
      Run_State_Machine(&motor_controller);   
    }
    Variable_Delay(15);
  } else if(adc_values.left < WALL_FOLLOW_SIDE_THRESHOLD_MIN && adc_values.left > WALL_FOLLOW_SIDE_THRESHOLD_MAX) {
    MotorController_t motor_controller = {FORWARD, {STOP, SPEED_35}};
    Run_State_Machine(&motor_controller);   
    MotorController_t motor_controller = {FORWARD, {SPEED_35, SPEED_35}};
    Run_State_Machine(&motor_controller);
  }
  */
}