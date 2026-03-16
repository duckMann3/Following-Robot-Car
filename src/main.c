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
#include "drivers/qei.h"

#include "modules/LED_FSM.h"
#include "modules/IR_Sensor.h"
#include "modules/Motor_Controller.h"
#include "modules/PID_Controller.h"

extern void DisableInterrupts(void);
extern void EnableInterrupts(void);
extern void WaitForInterrupt(void);

void Mode_Control_Module(void);
void Object_Follower(void);    
void Wall_Follower(void);      

FOLLOWER_STATES led_fsm_state = INACTIVE;
adc_readings_t adc_values;
volatile uint8_t new_data = 0;

void System_Init(void);
int main(void){	
  System_Init();
	LED = WHITE;
  // Timer3A_Start();
  while(1){
    ReadADCMedianFilter_Test(&adc_values);
    Variable_Delay(5);
    ADC1_Three_SharpIR_Output(0, adc_values.left, adc_values.center);
    // if(new_data) {
    //   ADC1_Three_SharpIR_Output(adc_values.left, adc_values.center, adc_values.right);
    //   new_data = 0; // Clear flag after processing
    // }

    Busy_Wait_Delay();
    LED = RED;
    Busy_Wait_Delay();
    // if(TIMER3_RIS_R & TIMER_RIS_TATORIS){
    //     TIMER3_ICR_R = TIMER_ICR_TATOCINT;
    //     LED = PURPLE;
    //     Busy_Wait_Delay();
    // }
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
  // QEI Init:
  QEI0_PortD_Init();
  QEI1_PortC_Init();
  QEIM0_Motor_1_Init();
  QEIM1_Motor_2_Init();
  EnableInterrupts();
}

void GPIOPortF_Handler(void) {
  Simple_Btn_Debounce();
  if(SW1_Is_Pressed()) {
  } else if(SW2_Is_Pressed()) {
  }
  SW_Intrpt_Clear();
}

// void ADC1Seq2_Handler(void) {
//     adc_readings_t adc_values;
//     ADC1_ISC_R = ADC_ISC_IN2; // Acknowledge interrupt
//     ReadADCMedianFilter_Test(&adc_values);
//     Variable_Delay(5);
//     ADC1_Three_SharpIR_Output(adc_values.right, adc_values.left, adc_values.center);
// }
void Timer3A_Handler(void) {
  TIMER3_ICR_R = TIMER_ICR_TATOCINT;  // Clear Timer3A interrupt flag
  ADC1_PSSI_R |= ADC_ACTSS_ASEN2; // Initiate SS2
  Busy_Wait_Delay();
  LED = PURPLE;
  Busy_Wait_Delay();
}
void ADC1Seq2_Handler(void){
     ADC1_ISC_R = ADC_ISC_IN2;   // Acknowledge interrupt
     // ADC1_PSSI_R = ADC_ACTSS_ASEN2; // Initiate SS2
     adc_values.center = ADC1_SSFIFO2_R & 0xFFF;
     adc_values.right = ADC1_SSFIFO2_R & 0xFFF;
     adc_values.left = ADC1_SSFIFO2_R & 0xFFF;
    new_data = 1; // Set flag to indicate new data is available
}