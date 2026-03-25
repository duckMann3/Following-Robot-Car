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

volatile int32_t left_speed = 0, right_speed = 0, speed_diff = 0;
uint32_t prev_left = 0, prev_right = 0;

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

  QEI0_PortD_Init();
  QEI1_PortC_Init();
  QEIM0_Motor_1_Init();
  QEIM1_Motor_2_Init();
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
  real_t Kp = 5; // Proportional gain for simple P controller (to be tuned)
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
        int32_t error_norm = error * -1;
        direction_change = BACKWARD;
        speed_test = Kp*0.25*-1;

      } else {         // If error > 0, object is too far: Move Forward
        direction_change = FORWARD; 
        speed_test = Kp*error;
        if(adc_values.left > adc_values.right && adc_values.left > DETECT_ON_THRESHOLD_MIN) {
          direction_change = LEFT;
          error_left = setpoint - adc_values.left;
          error_left = error_left * -1;
          speed_test = Kp*error_left*0.55;
        }
        
        if(adc_values.right > adc_values.left && adc_values.right > DETECT_ON_THRESHOLD_MIN) {
          direction_change = RIGHT;
          error_right = setpoint - adc_values.right;
          error_right = error_right * -1;
          speed_test = Kp*error_right*0.55;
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
  uint32_t BASE_SPEED = 2000;
  direction_t direction_change = IDLE;
  int32_t error = 0;
  int32_t error_left = 0, error_right = 0;
  real_t Kp = 0.25;
  // uint32_t setpoint = (WALL_FOLLOW_SIDE_THRESHOLD_MAX + WALL_FOLLOW_SIDE_THRESHOLD_MIN)/2; 
  uint32_t setpoint = 3150; // Target distance from wall (to be tuned)
  uint32_t speed_test = 0;
  Wall_Follower_State_t wall_state = NONE;
  uint8_t fallower_output[100];                              // For debugging
  char* str;
  /* NOTE:
   * Edge Case 1: Look out for the case where the robot "loses the wall"
   *  This can happen if the robot looks at the wall (left sensor goes INTO corner)
   *  BUT, if CENTER is > EMERGENCY_STOP, TURN!!!
   */ 

  // Set Flag ONCE:
  if((adc_values.left > WALL_FOLLOW_SIDE_THRESHOLD_MIN && adc_values.left < WALL_FOLLOW_SIDE_THRESHOLD_MAX)) {
    wall_state = LEFT_WALL;
    if(!set_flag) set_flag = 1;
    wall_detected = 1;
  } else if((adc_values.right > WALL_FOLLOW_SIDE_THRESHOLD_MIN && adc_values.right < WALL_FOLLOW_SIDE_THRESHOLD_MAX)) {
    wall_state = RIGHT_WALL;
    if(!set_flag) set_flag = 1;
    wall_detected = 1;
  } else if (!set_flag) {
    wall_state = NONE;
    Stop_Both_Wheels();
    wall_detected = 0; 
  } else {
    wall_detected = 0; 
  }

  // ===================================================
  //         WALL FOLLOWER LOGIC: TESTING 
  // ===================================================
  if(adc_values.center < WALL_FOUND_MAX && !wall_detected) {
    /* IF Nothing in Front && Wall Detected:
     * This SHOULD account for the case where the robot SHOULD turn away from the wall.
     */
    if(wall_state == LEFT_WALL) {
      if(turn_ticks != 2) {
        direction_change = FORWARD;
        turn_ticks++;
      } else {
        direction_change = LEFT;
				error = setpoint - adc_values.left; 
        turn_ticks = 0;
      }
    } else if(wall_state == RIGHT_WALL) {
      error = setpoint - adc_values.right; 
      direction_change = RIGHT;
      turn_ticks = 0;
    }
    left_speed = BASE_SPEED + (0.15*error);
    right_speed = BASE_SPEED - (0.25*error);
  } else if(adc_values.center < WALL_FOUND_MAX && wall_detected) {
    /* IF Nothing in Front && Wall NOT Detected:
     * This SHOULD account for the case where the robot SHOULD make a turn.
     */
    error = setpoint - adc_values.left; 
    direction_change = FORWARD;
//    left_speed = 3000;
//		right_speed = 3000;
		left_speed = BASE_SPEED + (Kp*error);
    right_speed = BASE_SPEED - (Kp*error);
    Start_Both_Wheels();
  } else {
    error = 800 - adc_values.center; 
    if(wall_state == LEFT_WALL) direction_change = RIGHT;
    if(wall_state == RIGHT_WALL) direction_change = LEFT;
    left_speed = BASE_SPEED + (0.25*error);
    right_speed = BASE_SPEED - (0.25*error);
    Start_Both_Wheels();
  }
  // left_speed = BASE_SPEED + (Kp*error);
  // right_speed = BASE_SPEED - (Kp*error);

  // ===================================================
  //          COMMENTED OUT FOR TESTING: Works
  // ===================================================
  // if(adc_values.left < WALL_FOLLOW_SIDE_THRESHOLD_MIN) {
  //     Start_Both_Wheels();
  //     direction_change = FORWARD;
  //     BASE_SPEED_LEFT = 4000;
  //     BASE_SPEED_RIGHT = 1000;
  // } else if(adc_values.center < WALL_FOUND_MAX) {
  //   Start_Both_Wheels();
  //   direction_change = FORWARD;
  //   uint32_t curr_left = -1*QEI0_POS_R;
  //   uint32_t curr_right = QEI1_POS_R;

  //   left_speed = (int32_t)(curr_left - prev_left);
  //   right_speed = (int32_t)(curr_right - prev_right);

  //   speed_diff = left_speed - right_speed;
  //   if(speed_diff < 0) {
  //     BASE_SPEED_LEFT += 2;
  //   } else if (speed_diff > 0) {
  //     BASE_SPEED_RIGHT += 1;
  //   } 
  //   prev_left = curr_left;
  //   prev_right = curr_right;
  // } else {
  //   Stop_Both_Wheels();  
  //   BASE_SPEED_LEFT = 4000;
  //   BASE_SPEED_RIGHT = 4000;
  //   if(wall_state == LEFT_WALL) direction_change = RIGHT;
  //   if(wall_state == RIGHT_WALL) direction_change = LEFT;
  //   Start_Both_Wheels();
  // }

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

  // wall_found = (wall_detected) ? 'Wall on Left' : 'Wall on Right';
  motor_controller = (MotorController_t){direction_change, {left_speed, right_speed}};
  Run_State_Machine(&motor_controller);
  sprintf((char*)fallower_output, "Center %d, Left %d, error: %d, Left Speed: %d, Right Speed: %d, Wall Detected: %d, direction: %s, turn ticks: %d\n\r", adc_values.center, adc_values.left, error, left_speed, right_speed, wall_detected, str, turn_ticks); 
  
  UART0_OutString(fallower_output);
  Variable_Delay(2);
}