// ModuleTest.c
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
// Example:
// #include module1_driver.h
#include "drivers/gpio.h"
#include "modules/LED_FSM.h"

// preprocessor directives for module name
// Example:
#define MODULE_1_TEST
#define LED_STATE_TEST

// functions prototypes
void System_Init(void);

// Test Initialization Functions:
void LED_Test_Init(void);         // Use to init LED State Output
void LED_Uart_Test_Init(void);    // Use to init UART for LED State Output

void PWM_Test_Init(void);         // Use to init PWM for Duty Cycle Control
void Motor_Controller_Test_Init(void); // Use to init Motor Controller

void ADC_Potentiometer_Test_Init(void);
void ADC_SharpIR_Test_Init(void);


void Wall_Finder_Test_Init(void);

// Test Control Functions:
void PWM_Duty_Cycle_Control(void);
void Motor_Controller(void);

volatile FOLLOWER_STATES initial_state = INACTIVE;
// Module test function prototypes
#if defined(MODULE_1_TEST)
void Module_1_Test(void);
#endif

int main(void){
  System_Init();
	
  while(1){
    // Call individual module test functions here
	// Example:
	#if defined(MODULE_1_TEST)
	Module_1_Test();
	#endif
  }
}

void System_Init(void){
  // Example:
  #if defined(MODULE_1_TEST)
  Module_1_Init();
  #endif	
}

// Module test function definitions
#if defined(MODULE_1_TEST)
void Module_1_Test(void){
  LED_State_Control(initial_state); 
  LED_State_Toggle_Handler(&initial_state);
}

void Module_1_Init(void) {
  PortF_Switch_LED_Init();
  Activate_SW_Intrpt();
}
#endif

void ADC_Potentiometer_Test_Init(void) {
	PortF_Init();
  PortE_Init();
  UART0_Init();
  ADC0_Potentiometer_Seq3_Ch0();
}

void ADC_SharpIR_Test_Init(void) {
  PortF_Init();
  PortE_Init();
  UART0_Init();
  ADC1_SharpIR_Seq2();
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

void Wall_Finder_Test_Init(void) {
  PortF_Init();
  PortE_Init();
  ADC1_SharpIR_Seq2();
  motor_speed = 9800;
  // ADC1_ACTSS_R &= ~ADC1_ACTIVATE_SS2;           // Enable sample sequencer 3
}



// void PWM_Duty_Cycle_Control(void) {
//   PWM_Motor_Disable();
// }
 
// void Motor_Controller(void) {
// 
//}
void Wall_Finder_Motor_Controller(uint16_t speed) {
  if(speed > 0) {
    Set_Left_Speed(speed);
    Set_Right_Speed(speed);
    Start_Both_Wheels();
  } else {
    Stop_Both_Wheels();
  }
}