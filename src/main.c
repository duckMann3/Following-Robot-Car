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

extern void DisableInterrupts(void);
extern void EnableInterrupts(void);
extern void WaitForInterrupt(void);

// ==========================================================
//      TEST FUNCTIONS (TRANSFER & MODIFY IN MODULETESTS.C)
// ==========================================================
volatile uint32_t motor_speed = 0;
volatile uint32_t wall_follower_ir_value = 0;
FOLLOWER_STATES led_fsm_state = INACTIVE;

void System_Init(void);
  unsigned long frwdleft, frwdright, ahead;
  volatile adc_readings_t adc_values;
int main(void){	
  System_Init();
  LED = WHITE;
  Variable_Delay(10);
  // volatile uint32_t ir_adc_value = 0;
  // uint32_t left = 0;
  // uint32_t right = 0;
  // uint32_t center = 0;
  // Variable_Delay(10);
  // PWM_Test_Speed_Changer();
  // Romi_Chassis_Test_1();
  ADC_Init298();        // initialize ADC to sample AIN2 (PE1), AIN9 (PE4), AIN8 (PE5)
  while(1){
    // ReadADCMedianFilter(&ahead, &frwdright, &frwdleft);
    ADC_In298(&ahead, &frwdright, &frwdleft);
    ADC1_Three_SharpIR_Output(frwdleft, ahead, frwdright);
		Variable_Delay(10);
    // ============ SHARP IR TESTING ============:
    // ADC_One_SharpIR_Read();
    // ir_adc_value = ADC1_Single_Channel_InSeq2();
    // ADC1_Three_Channel_InSeq2_Test(&left, &center, &right);
    // if(ir_adc_value > 2048) {
    //   LED = GREEN;
    // } else {
    //   LED = RED;
    // }
    // ADC1_Three_SharpIR_Output(left, center, right);
    // Variable_Delay(10);
    // ============================================================
    //                        SHARP IR SENSOR  
    // ============================================================

    // ============================================================
    //          COMMENTED OUT TEST CODE FOR MOTOR CONTROLLER  
    // ============================================================
    // if(led_fsm_state == INACTIVE) {
    //   Stop_Both_Wheels();
    // } else {
    //   Start_Both_Wheels();
    // }
    // LED_State_Control(led_fsm_state);
    // Romi_Chassis_Test_1();
    // wall_follower_ir_value = ADC1_InSeq2();
    // Wall_Finder_With_Toggle(wall_follower_ir_value);
  }
}
// ===================================
//      INITIALIZATION FUNCTIONS
// ===================================
void System_Init(void) {
  DisableInterrupts();
  PLL_Init();                         // Initialize PLL to 16 MHz
  PortF_Switch_LED_Init();            // Initialize Port F for switch and LED control
  Activate_SW_Intrpt();               // Activate switch interrupts
  UART0_Init();                      // Initialize UART0 for serial communication
  // ============ SHARP IR TESTING ============:
  // PortE_Sharp_IR_Init();              // Initialize Port E for Sharp IR sensor input
  // ADC1_SharpIR_Seq2_Init();           // Initialize ADC1 Sample Sequencer 2 for Sharp IR sensors
  ADC_Init298();                      // Initialize ADC0 for potentiometer and IR sensor testing
  //  ======== COMMENTED OUT FOR MOTOR TESTING: ============
  // PortB_Direction_Init();          // Initialize Port B for direction control
  // PortD_PWM_Init();                // Initialize Port D for PWM output
  //PWM_M1_Init();                   // Initialize PWM Module 1 
  EnableInterrupts();
}

void GPIOPortF_Handler(void) {
  Simple_Btn_Debounce();
  if(SW1_Is_Pressed()) {
    ADC1_SharpIR_Seq2_Enable();
  } else if(SW2_Is_Pressed()) {
    ADC1_SharpIR_Seq2_Disable();
  }
  SW_Intrpt_Clear();
}
