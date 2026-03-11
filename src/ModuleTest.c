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
// Drivers
#include "drivers/system_clock.h"
#include "drivers/timers.h"
#include "drivers/gpio.h"
#include "drivers/uart.h"
// Modules
#include "modules/LED_FSM.h"
#include "modules/IR_Sensor.h"
#include "modules/Motor_Controller.h"
// ====================================================
//    PREPROCESSOR DIRECTIVES FOR MODULE NAMES
// ====================================================
#define TEST_1_PLL_UART_OUT
#define TEST_2_LED_FSM
#define TEST_3_ADC_SHARP_IR
#define TEST_4_SPEED_CONTROLLER
#define TEST_5_DIRECTION_CONTROLLER
#define TEST_6_MODE_CONTROL
// ====================================================
//              FUNCTIONS PROTOTYPES
// ====================================================
void System_Init(void);
// ====================================================
//              TEST INITIALIZATION FUNCTIONS
// ====================================================
// Test Module 1:
void PLL_UART_Test_Module(void);             // Use to init PLL and UART for output
void PLL_UART_Test_Init(void);               // Use to init PLL and UART for output
// Test Module 2:
void LED_FSM_Test_Module(void);              // Use to init LED FSM module for testing
void LED_FSM_Test_Init(void);                // Use to init LED FSM module for testing
// Test Module 3:
void ADC_SharpIR_Test_Module(void);          // Use to init ADC for Sharp IR sensor testing
void ADC_SharpIR_Test_Init(void);            // Use to init ADC for Sharp IR sensor testing
// Test Module 4:
void Speed_Controller_Test_Module(void);     // Use to init Speed Controller module for testing
void PWM_Test_Speed_Changer_FSM(void);       // Use to test changing speed of motor using PWM
void Speed_Controller_Test_Init(void);       // Use to init Speed Controller module for testing
// Test Module 5:
void Direction_Controller_Test_Module(void); // Use to init Direction Controller module for testing
void PWM_Test_Direction_FSM(void);           // Use to test changing direction of motor using PWM
void Direction_Controller_Test_Init(void);   // Use to init Direction Controller module for testing
// Test Module 6:
void Mode_Control_Test_Module(void);         // Use to init Mode Control module for testing
void Mode_Control_Test_Init(void);           // Use to init Mode Control module for testing

// Module test function prototypes
#if defined(TEST_1_PLL_UART_OUT)
#endif

int main(void){
  System_Init();
	
  while(1){
    // Call individual module test functions here
    #if defined(TEST_1_PLL_UART_OUT)
    #endif
  }
}

void System_Init(void){
  #if defined(TEST_1_PLL_UART_OUT)
    PLL_UART_Test_Init();
  #endif	
}

// ============================================
//      MODULE TEST FUNCTION DEFINITIONS
// ============================================
// PLL Test Using UART Output:
#if defined(TEST_1_PLL_UART_OUT)
void PLL_UART_Test_Module(void){
  UART0_OutString("Hello, World! This is a PLL test using UART output.\n");
}
void PLL_UART_Test_Init(void) {
  UART0_Init();
  PLL_Init();
}
#endif

// Test LED FSM:
#if defined(TEST_2_LED_FSM)
void LED_FSM_Test_Module(void) {
  static FOLLOWER_STATES initial_state = INACTIVE;
  LED_State_Control(initial_state); 
  LED_State_Toggle_Handler(&initial_state); // Note replace with GPIOPortF_Handler()
}
void LED_FSM_Test_Init(void) {
  PortF_Switch_LED_Init();
  Activate_SW_Intrpt();
}
#endif

#if defined(TEST_3_ADC_SHARP_IR)
void ADC_SharpIR_Test_Module(void) {
  unsigned long left, center, right;
  ADC1_Three_Channel_InSeq2_Test(&left, &center, &right);
  ADC1_Three_SharpIR_Output(left, center, right);
}
void ADC_SharpIR_Test_Init(void) {
  PortF_Switch_LED_Init();
  PortE_Sharp_IR_Init();
  ADC1_SharpIR_Seq2_Init();
}
#endif

#if defined(TEST_4_SPEED_CONTROLLER)
void Speed_Controller_Test_Module(void) {
  PWM_Test_Speed_Changer();
}

void PWM_Test_Speed_Changer_FSM(void) {
	MotorController_t motor_controller;
	LED = GREEN;
	Start_Both_Wheels();
	motor_controller = (MotorController_t){FORWARD, {SPEED_35, SPEED_35}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(10);

	motor_controller = (MotorController_t){FORWARD, {SPEED_35, SPEED_35}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(10);

	motor_controller = (MotorController_t){FORWARD, {SPEED_60, SPEED_60}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(10);
	
	motor_controller = (MotorController_t){FORWARD, {SPEED_35, SPEED_35}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(5);

	motor_controller = (MotorController_t){FORWARD, {SPEED_80, SPEED_80}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(5);

	Stop_Both_Wheels();
}

void Speed_Controller_Test_Init(void) {
  PortD_PWM_Init();
  PortB_Direction_Init();
  PWM_M1_Init();
}
#endif

#if defined(TEST_5_DIRECTION_CONTROLLER)
void Direction_Controller_Test_Module(void) {

}
void PWM_Test_Direction_FSM(void) {
  MotorController_t motor_controller;
  LED = GREEN;
  Start_Both_Wheels();
  motor_controller = (MotorController_t){FORWARD, {SPEED_35, SPEED_35}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(10);

  motor_controller = (MotorController_t){BACKWARD, {SPEED_35, SPEED_35}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(10);

  motor_controller = (MotorController_t){LEFT, {SPEED_35, SPEED_60}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(10);
  
  motor_controller = (MotorController_t){RIGHT, {SPEED_60, SPEED_35}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(5);

  // Left Pivot
  motor_controller = (MotorController_t){LEFT, {STOP, SPEED_60}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(5);

  // Right Pivot
  motor_controller = (MotorController_t){RIGHT, {SPEED_60, STOP}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(5);

  // Backward Left Turn
  motor_controller = (MotorController_t){~LEFT, {SPEED_35, SPEED_60}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(5);

  // Backward Right Turn
  motor_controller = (MotorController_t){~RIGHT, {SPEED_60, SPEED_35}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(5);

  // Backward Left Pivot
  motor_controller = (MotorController_t){~LEFT, {STOP, SPEED_60}};
  Run_State_Machine(&motor_controller)
  Variable_Delay(5);

  // Backward Right Pivot
  motor_controller = (MotorController_t){~RIGHT, {SPEED_60, STOP}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(5);

  // Stop
  motor_controller = (MotorController_t){IDLE, {STOP, STOP}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(5);

  Stop_Both_Wheels();
}
void Direction_Controller_Test_Init(void) {
  PortD_PWM_Init();
  PortB_Direction_Init();
  PWM_M1_Init();
}
#endif

#if defined(TEST_6_MODE_CONTROL)
void Mode_Control_Test_Module(void) {
  static FOLLOWER_STATES initial_state = INACTIVE;
  LED_State_Control(initial_state); 
  LED_State_Toggle_Handler(&initial_state); // Note replace with GPIOPortF_Handler()
  switch(initial_state) {
    case INACTIVE:
      Stop_Both_Wheels();
      break;
    case ACTIVE_MODE_1:
      Object_Follower_Test();
      break;
    case ACTIVE_MODE_2:
      Wall_Follower_Test();
      break;
    default:
      Stop_Both_Wheels();
  }
}         
void Object_Follower_Test(void) {

}
void Wall_Follower_Test(void) {

}
void Mode_Control_Test_Init(void) {
  // Init LED:
  PortF_Switch_LED_Init();
  Activate_SW_Intrpt();
  // Init ADC:
  PortE_Sharp_IR_Init();
  ADC1_SharpIR_Seq2_Init();
  // Init Motors:
  PortD_PWM_Init();
  PortB_Direction_Init();
  PWM_M1_Init();
}
#endif
