// LED_FSM.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// This module implements the module test functions and logic for the LED_FSM module. This 
// includes writing to the PC terminal when it changes the LED state and also implementing the LED state toggle logic.
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#include "LED_FSM.h"
#include "../tm4c123gh6pm.h"
#include "../drivers/gpio.h"
#include "../drivers/timers.h"

output_string led_state_str;
// ===================================
//      TEST & CONTROLLER FUNCTIONS
// ===================================

void LED_State_Control(FOLLOWER_STATES State) {
    switch(State) {
      case INACTIVE:
        LED = RED;
        break;
      case ACTIVE_MODE_1:
        LED = BLUE;
        break;
      case ACTIVE_MODE_2:
        LED = GREEN;
        break;
      default:
        LED = PURPLE;
        break;
    }
}

void LED_State_Toggle_Handler(FOLLOWER_STATES* State) {
  if(SW1_Is_Pressed()) {
    if(*State == INACTIVE) {
      *State = ACTIVE_MODE_1;
    } else {
      *State = INACTIVE;
    }
  }

  if(SW2_Is_Pressed()) {
    if(*State == ACTIVE_MODE_1) {
      *State = ACTIVE_MODE_2;
    } else if(*State == ACTIVE_MODE_2) {
      *State = ACTIVE_MODE_1;
    }
  } 
}

void LED_State_Output(FOLLOWER_STATES State) {
  switch(State) {
      case INACTIVE:
        sprintf((char*)led_state_str, "The current state is INACTIVE\n\r");
        break;
      case ACTIVE_MODE_1:
        sprintf((char*)led_state_str, "The current state is MODE 1\n\r");
        break;
      case ACTIVE_MODE_2:
        sprintf((char*)led_state_str, "The current state is MODE 2\n\r");
        break;
      default:
        sprintf((char*)led_state_str, "The current state is STOP_MOTOR\n\r");
        break;
  }
  UART0_OutString(led_state_str);
}

// void GPIOPortF_Handler(void) {
//   Simple_Btn_Debounce();
//   if(SW1_Is_Pressed()) {
//       // ADC1_ACTSS_R ^= ADC1_ACTIVATE_SS2;           // Enable sample sequencer 3
//       // follower_states = ACTIVE_MODE_1;
//   }
// }