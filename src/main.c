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
#include <stdio.h>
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

void System_Init(void);
int main(void){	
  System_Init();
  Timer3A_Start();
  while(1){
    LED_State_Control(State);
    switch(State) {
      case INACTIVE: 
        Stop_Both_Wheels(); // Stay idle, waiting for user input to activate modes
        break;
      case ACTIVE_MODE_1:
        Object_Follower();  
        break;
      case ACTIVE_MODE_2:
        Wall_Follower();
        break;
      default:
        State = INACTIVE;   // Reset to safe state on invalid state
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
  PLL_Init();                  // Initialize PLL to 16 MHz
  PortB_Gptm_Init();
	Timer3A_Init();              // Initialize Timer3A for periodic interrupts (for Timer Trigger)
  // UART Init:
  UART0_Init();                // Initialize UART0 for serial communication (115200 Baud Rate)
  // LED Init:
  PortF_Switch_LED_Init();     // Initialize Port F for switch and LED control
  Activate_SW_Intrpt();        // Activate switch interrupts
  // ADC Init:
	PortE_Sharp_IR_Init();
  ADC1_SharpIR_Seq2_Init();    // Initialize ADC1 SS2 for Sharp IR sensor readings
	// PWM Init:
  PortD_PWM_Init();
  PortB_Direction_Init();
  PWM_M1_Init();               // Initialize PWM for motor control
  EnableInterrupts();
}
// ==========================================
//     GPIO PORTF HANDLER FOR MODE SWITCH 
// ==========================================
void GPIOPortF_Handler(void) {
  Simple_Btn_Debounce();
  LED_State_Toggle_Handler(&State); // Note replace with GPIOPortF_Handler()
  if(State == ACTIVE_MODE_1 || State == ACTIVE_MODE_2) {
    for(int i = 0; i < 10; i++) {
      ReadADCMedianFilter(&adc_values);
    } 
  }
  SW_Intrpt_Clear();
}
// ===============================================
//     TIMER TRIGGER HANDLER FOR ADC READINGS 
// ===============================================
void ADC1Seq2_Handler(void){
  ADC1_ISC_R = ADC_ISC_IN2;   // Acknowledge interrupt
  ReadADCMedianFilter_Test(&adc_values);
}
// ===============================
//     MODE 1 OBJECT FOLLOWER 
// ===============================
void Object_Follower(void) {
  // Helper Variables:
  static ObjectState_t object_state = OBJECT_OUT_OF_RANGE;  // Keep track of Object within Range (Approx. 20 cm)
  static direction_t direction_change = IDLE;               // Keep track of direction state of motors
  static uint32_t ticks = 0;                                // Keep track of passage of time
  MotorController_t motor_controller;
  uint8_t object_output[100]; // Buffer for UART output 
  char* str;
  uint8_t in_range = 0;

  // Measurement & Control Variables:
  real_t Kp = 2.75;                                           // Proportional gain for simple P controller 
  uint32_t MOTOR_SPEED = 0;
  int32_t error = 0, error_left = 0, error_right = 0;
  // Detect_Object_State(&State, adc_values, &object_state, &ticks);   // Object In Range Logic
  if(ADC_Read_Min(&adc_values, EMERGYENCY_STOP_10CM_MAX) && ticks > DETECT_EMRGENCY_TICK) {
      object_state = OBJECT_OUT_OF_RANGE;
      State = INACTIVE;
      Stop_Both_Wheels();
      ticks = 0;
  } else if((ADC_Read_Detect(&adc_values)) && ticks > DETECT_ON_TICK) {
      object_state = OBJECT_IN_RANGE;
      ticks = 0;
  } else if (ticks > DETECT_OFF_TICK) {
      object_state = OBJECT_OUT_OF_RANGE;
      ticks = 0;
  }  
  ticks++;

  switch(object_state) {
    case OBJECT_IN_RANGE:
      Start_Both_Wheels();
      error = SET_POINT_MODE_1 - adc_values.center;
      if (error < 0) { // If error < 0, objecct is too close: Move Backward
        int32_t error_norm = error * -1;
        direction_change = BACKWARD;
        MOTOR_SPEED = (Kp/2)*error*NORM_ERR;
      } else {         // If error > 0, object is too far: Move Forward
        direction_change = FORWARD; 
        MOTOR_SPEED = Kp*error;
        // Detect Left Side:
        if(adc_values.left > adc_values.right && adc_values.left > DETECT_ON_LEFT_MAX) {
          direction_change = LEFT;
          error_left = SET_POINT_MODE_1 - adc_values.left;
          error_left = error_left*NORM_ERR;
          MOTOR_SPEED = Kp*error_left;
        } 
        
        // Detect Right Side:
        if(adc_values.right > adc_values.left && adc_values.right > DETECT_ON_RIGHT_MAX) {
          direction_change = RIGHT;
          error_right = SET_POINT_MODE_1 - adc_values.right;
          error_right = error_right*NORM_ERR;
          MOTOR_SPEED = Kp*error_right;
        } 
      }
      if(MOTOR_SPEED > 4000) Stop_Both_Wheels();
      motor_controller = (MotorController_t){direction_change, {MOTOR_SPEED, MOTOR_SPEED}};
      Run_State_Machine(&motor_controller);
      break;
    case OBJECT_OUT_OF_RANGE:
      Stop_Both_Wheels();
      direction_change = IDLE;
      break;
    default:
      Stop_Both_Wheels();
      direction_change = IDLE;
      break;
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
    case IDLE:
      str = "IDLE"; 
      break;
  }
  in_range = (object_state == OBJECT_IN_RANGE) ? 1 : 0;
  // sprintf((char*)object_output, "Center %d, Left %d, Right %d, error: %d, ticks: %d, object in range: %d, speed %d, direction: %s\n\r", adc_values.center, adc_values.left, adc_values.right, error, ticks, in_range, MOTOR_SPEED, str);
  // UART0_OutString(object_output);
  // Variable_Delay(2);
}

void Wall_Follower(void) {
  MotorController_t motor_controller;
  static uint8_t set_flag = 0;
  static uint8_t wall_detected = 0;
  static Wall_Follower_State_t wall_state = NONE;
  static uint16_t turn_ticks = 0;
  static int32_t left_speed = 0, right_speed = 0;  // Speed adjustment for motor controller
  uint32_t BASE_SPEED = 6000;
  direction_t direction_change = IDLE;
  int32_t error = 0;
  int32_t error_left = 0, error_right = 0;
  real_t Kp = 0.05;
  uint32_t setpoint = 3050; // Target distance from wall (to be tuned)
  uint32_t speed_test = 0;
  Wall_Follower_State_t wall_state = NONE;
  uint8_t fallower_output[100];                              // For debugging
  char* str;

  if(adc_values.center > 4005) {  // If no wall detected, set flag to 0 to indicate wall lost
    Stop_Both_Wheels();
    State = INACTIVE;
  }

  // Set Flag ONCE:
  if(adc_values.left > WALL_FOLLOW_SIDE_THRESHOLD_MIN && adc_values.left < WALL_FOLLOW_SIDE_THRESHOLD_MAX) {
    if(!set_flag) { 
      wall_state = LEFT_WALL;
      set_flag = 1;
    }
    wall_detected = 1;
  } else if(adc_values.right > WALL_FOLLOW_SIDE_THRESHOLD_MIN && adc_values.right < WALL_FOLLOW_SIDE_THRESHOLD_MAX) {
    if(!set_flag) { 
      wall_state = RIGHT_WALL;
      set_flag = 1;
    }
    wall_detected = 1;
  } 
  else if (!set_flag) {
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
      error = setpoint - adc_values.left; 
      if(turn_ticks <= 1) {
        direction_change = FORWARD;
        turn_ticks++;
      } else {
        direction_change = LEFT;
        turn_ticks = 0;
      }
      left_speed = BASE_SPEED + (0.1*error);
      right_speed = BASE_SPEED - (0.25*error);
    } else if(wall_state == RIGHT_WALL) {
      error = setpoint - adc_values.right; 
      if(turn_ticks <= 1) {
        direction_change = FORWARD;
        turn_ticks++;
      } else {
        direction_change = RIGHT;
        turn_ticks = 0;
      }
      left_speed = BASE_SPEED - (0.1*error);
      right_speed = BASE_SPEED + (0.15*error);
    }

  } else if(adc_values.center < WALL_FOUND_MAX && wall_detected) {
    /* IF Nothing in Front && Wall NOT Detected:
     * This SHOULD account for the case where the robot SHOULD make a turn.
     */
    error = setpoint - adc_values.left; 
    direction_change = FORWARD;
		left_speed = BASE_SPEED + (Kp*error);
    right_speed = BASE_SPEED - (Kp*error);
    Start_Both_Wheels();
  } 
  else if(adc_values.center > WALL_FOUND_MAX) {
    // error = 1800 - adc_values.center; 
    if(wall_state == LEFT_WALL) {
      direction_change = RIGHT;
      left_speed = 2500;
      right_speed = 4000;
    }
    if(wall_state == RIGHT_WALL) {
      direction_change = LEFT;
      left_speed = 4000;
      right_speed = 2500;
    }

    Start_Both_Wheels();
  }

  else {
    left_speed = 0;
    right_speed = 0;
    Stop_Both_Wheels();
    direction_change = IDLE;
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

  // wall_found = (wall_detected) ? 'Wall on Left' : 'Wall on Right';
  motor_controller = (MotorController_t){direction_change, {left_speed, right_speed}};
  Run_State_Machine(&motor_controller);
  sprintf((char*)fallower_output, "Center %d, Left %d, error: %d, Left Speed: %d, Right Speed: %d, Wall Detected: %d, direction: %s, turn ticks: %d\n\r", adc_values.center, adc_values.left, error, left_speed, right_speed, wall_detected, str, turn_ticks); 
  
  UART0_OutString(fallower_output);
  Variable_Delay(2);
  /*
  // Helper Variables:
  static Wall_Follower_State_t wall_flag = NONE;   // Keep track of wall position (left, right, none)
  static direction_t direction_change = IDLE;       // Keep track of direction state of motors
  static uint8_t set_flag = 0;                      // Set flag to determine whether robot has detected a wall at least once (to prevent false turns at startup)  
  static uint8_t wall_detected = 0;                 // Set if wall (left or right) is detected
  static uint8_t turn_ticks = 0;                    // Keep track of ticks for timed turns when wall is lost
  MotorController_t motor_controller;

  // Measurement & Control Variables:
  static int32_t left_speed = 0, right_speed = 0;  // Speed adjustment for motor controller
  int32_t error = 0, error_left = 0, error_right = 0; // Error for Center, Left, & Right Readings
  real_t Kp = 0.25;                                // Proportional gain for simple P controller 

  uint8_t fallower_output[150]; // Buffer for UART output
  char* dir;
  char* wall_check;

  if(adc_values.center > 4045) {  // If no wall detected, set flag to 0 to indicate wall lost
    Stop_Both_Wheels();
    State = INACTIVE;
  }

  // Set Flag ONCE:
  if((adc_values.left > WALL_FOLLOW_SIDE_THRESHOLD_MIN 
      && adc_values.left < WALL_FOLLOW_SIDE_THRESHOLD_MAX) && set_flag == 0) {   // If left wall detected: set flag once & set wall detected
    wall_flag = LEFT_WALL;
    if(set_flag == 0) set_flag = 1;
    wall_detected = 1;
  } else if((adc_values.right > WALL_FOLLOW_SIDE_THRESHOLD_MIN 
              && adc_values.right < WALL_FOLLOW_SIDE_THRESHOLD_MAX) && set_flag == 0) {  // If right wall detected: set flag once & set wall detected
    wall_flag = RIGHT_WALL;
    if(set_flag == 0) set_flag = 1;
    wall_detected = 1;
  } else if (set_flag == 0) {   // If Flag NOT Set & no wall detected
    wall_flag = NONE;
    Stop_Both_Wheels();
    wall_detected = 0; 
  } else {                  // If Flag Set BUT no wall detected
    wall_detected = 0; 
  }

  if(adc_values.center < WALL_FOUND_MAX && !wall_detected) {
    Start_Both_Wheels();
    if(turn_ticks <= TURN_TICKs) {        // If wall lost, go forward for a few ticks to avoid running into the wall
        direction_change = FORWARD;
        turn_ticks++;
    } else {
      if(wall_flag == LEFT_WALL) {   // If wall flag is left, turn left to clear wall
        direction_change = LEFT;
				error = SET_POINT_MODE_2 - adc_values.left; 
        turn_ticks = 0;
      } if(wall_flag == RIGHT_WALL) {  // If wall flag is right, turn right to clear wall
        direction_change = RIGHT;
        error = SET_POINT_MODE_2 - adc_values.right; 
        turn_ticks = 0;
      }
    }
    // left_speed = BASE_SPEED + (0.15*error);
    // right_speed = BASE_SPEED - (0.25*error);
  } else if(adc_values.center < WALL_FOUND_MAX && wall_detected) { 
    Start_Both_Wheels();
    direction_change = FORWARD;
    if(wall_flag == LEFT_WALL) error = SET_POINT_MODE_2 - adc_values.left;
    if(wall_flag == RIGHT_WALL) error = SET_POINT_MODE_2 - adc_values.right;
  } else {
    if(wall_flag == LEFT_WALL) direction_change = RIGHT;
    if(wall_flag == RIGHT_WALL) direction_change = LEFT;
    error = SET_POINT_CENTER - adc_values.center; 
  }
  left_speed = BASE_SPEED + (Kp*error);
  right_speed = BASE_SPEED - (Kp*error);
  motor_controller = (MotorController_t){direction_change, {left_speed, right_speed}};
  Run_State_Machine(&motor_controller);
  switch(direction_change) {
    case FORWARD:
      dir = "FORWARD";
      break;
    case BACKWARD:
      dir = "BACKWARD";
      break;
    case LEFT:
      dir = "LEFT";
      break;
    case RIGHT:
      dir = "RIGHT";
      break;
    case IDLE:
      dir = "IDLE"; 
      break;
  }

  switch(wall_flag) {
    case LEFT_WALL:
      wall_check = "Left Wall";
      break;
    case RIGHT_WALL:
      wall_check = "Right Wall";
      break;
    case NONE:
      wall_check = "None";
      break;
  }
  sprintf((char*)fallower_output, "Center %d, Left %d, error: %d, Left Speed: %d, Right Speed: %d, direction: %s, set flag: %d, wall: %s\n\r", adc_values.center, adc_values.left, error, left_speed, right_speed, dir, set_flag, wall_check); 
  UART0_OutString(fallower_output);
  Variable_Delay(2);
  */
}