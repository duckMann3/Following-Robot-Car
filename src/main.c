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
#include "gpio.h"
#include "uart.h"
#include "clock.h"
#include "timers.h"
#include "pwm.h"
#include "adc.h"

#define MAX_STR_LEN 50

extern void DisableInterrupts(void);
extern void EnableInterrupts(void);
extern void WaitForInterrupt(void);

uint8_t str[MAX_STR_LEN];
// ==========================================================
//      TEST FUNCTIONS (TRANSFER & MODIFY IN MODULEtESTS.C)
// ==========================================================
// Test Initialization Functions:
void LED_Test_Init(void);         // Use to init LED State Output
void LED_Uart_Test_Init(void);    // Use to init UART for LED State Output
void PWM_Test_Init(void);         // Use to init PWM for Duty Cycle Control
void Motor_Controller_Test_Init(void); // Use to init Motor Controller
void ADC_Potentiometer_Test_Init(void);
void ADC_SharpIR_Test_Init(void);

// Test Control Functions:
void LED_State_Output(void);
void LED_State_Control(void);
void PWM_Duty_Cycle_Control(void);
void Motor_Controller(void);
void ADC_Potentiometer_Read(void);
void ADC_Potentiometer_Output(void);
void ADC_SharpIR_Read(void);
void ADC_SharpIR_Output(void);

void System_Init(void);
volatile FOLLOWER_STATES follower_states = INACTIVE;
volatile uint32_t adc_value = 0;

int main(void){	
  System_Init();

  while(1){
    ADC_SharpIR_Read();
  }
}

// ===================================
//      INITIALIZATION FUNCTIONS
// ===================================
void System_Init(void) {
  DisableInterrupts();
  PLL_Init();                      // Initialize PLL to 16 MHz
  //ADC_Potentiometer_Test_Init();     // Initialize ADC for Potentiometer
	ADC_SharpIR_Test_Init();
	EnableInterrupts();
}

void LED_Test_Init(void) {
    PortF_Init();
    Activate_SW_Intrpt();
}

void LED_Uart_Test_Init(void) {
    UART0_Init(); 
}

void PWM_Test_Init(void) {
  PortD_Init();
  PWM_M1_Init();
}

void Motor_Controller_Test_Init(void) {
  PWM_Test_Init();
  PortC_Init();
}

void ADC_Potentiometer_Test_Init(void) {
	PortF_Init();
  PortE_Init();
  UART0_Init();
  ADC0_Potentiometer_Seq3_Ch0();
}

void ADC_SharpIR_Test_Init(){
	PortF_Init();
	PortE_Init();
	UART0_Init();
	ADC1_SharpIR_Seq2();
}	

// ===================================
//      TEST & CONTROLLER FUNCTIONS
// ===================================
void LED_State_Control(void) {
    Busy_Wait_Delay();
    switch(follower_states) {
      case INACTIVE:
        PF1 |= RED;
        PF2 &= ~BLUE;
        PF3 &= ~GREEN;
        break;
      case ACTIVE_MODE_1:
        PF1 &= ~RED;
        PF2 |= BLUE;
        PF3 &= ~GREEN;
        break;
      case ACTIVE_MODE_2:
        PF1 &= ~RED;
        PF2 &= ~BLUE;
        PF3 |= GREEN;
        break;
    }
}

void LED_State_Output(void) {
  switch(follower_states) {
      case INACTIVE:
        sprintf((char*)str, "The current state is INACTIVE\n\r");
        break;
      case ACTIVE_MODE_1:
        sprintf((char*)str, "The current state is MODE 1\n\r");
        break;
      case ACTIVE_MODE_2:
        sprintf((char*)str, "The current state is MODE 2\n\r");
        break;
  }
  UART0_OutString(str);
}

void GPIOPortF_Handler(void) {
  Simple_Btn_Debounce();
  if(GPIO_PORTF_RIS_R & SW1_MASK) {
    if(follower_states == INACTIVE) {
      follower_states = ACTIVE_MODE_1;
    } else {
      follower_states = INACTIVE;
    }
  }

  if(GPIO_PORTF_RIS_R & SW2_MASK) {
    if(follower_states == ACTIVE_MODE_1) {
      follower_states = ACTIVE_MODE_2;
    } else if(follower_states == ACTIVE_MODE_2) {
      follower_states = ACTIVE_MODE_1;
    }
  } 
  LED_State_Output();
  GPIO_PORTF_ICR_R |= (SW1_MASK | SW2_MASK);         // PORTF: Acknowledge Interrupt Flag
}

void PWM_Duty_Cycle_Control(void) {
  PWM_Motor_Disable();
}

void Motor_Controller(void) {

}

void ADC_Potentiometer_Read(void) {
  adc_value = ADC0_InSeq3();
  if(adc_value > 2048) {
    LED = GREEN;
  } else {
    LED = RED;
  }
  ADC_Potentiometer_Output();
}

void ADC_Potentiometer_Output(void) {
  sprintf((char*)str, "ADC Value: %d\n\r", adc_value);
  UART0_OutString(str);
}


void ADC_SharpIR_Read(void){
	ir_adc_value = ADC1_InSeq2();
	if(ir_adc_value > 2048){
		LED = GREEN;
	}
	else{
		LED = RED;
	}
}