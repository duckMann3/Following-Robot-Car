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
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include "drivers/system_clock.h"
#include "drivers/timers.h"
#include "drivers/gpio.h"
#include "drivers/uart.h"
#include "drivers/pwm.h"
#include "drivers/adc.h"
#include "drivers/qei.h"
// Modules
#include "modules/LED_FSM.h"
#include "modules/IR_Sensor.h"
#include "modules/Motor_Controller.h"
// ====================================================
//    PREPROCESSOR DIRECTIVES FOR MODULE NAMES
// ====================================================
// #define TEST_1_PLL_UART_OUT
// #define TEST_2_LED_FSM
// #define TEST_3_ADC_SHARP_IR
// #define TEST_4_SPEED_CONTROLLER
// #define TEST_5_DIRECTION_CONTROLLER
#define TEST_6_MODE_CONTROL
// #define TEST_7_QEI_ENCODER
//#define TEST_8_PID_Controller
// ====================================================
//              FUNCTIONS PROTOTYPES
// ====================================================
void System_Init(void);
// ====================================================
//              TEST INITIALIZATION FUNCTIONS
// ====================================================
// Test Module 1:
#if defined(TEST_1_PLL_UART_OUT)
void PLL_UART_Test_Module(void);             // Use to init PLL and UART for output
void PLL_UART_Test_Init(void);               // Use to init PLL and UART for output
#endif
// Test Module 2:
#if defined(TEST_2_LED_FSM)
void LED_FSM_Test_Module(void);              // Use to init LED FSM module for testing
void LED_FSM_Test_Init(void);                // Use to init LED FSM module for testing
#endif
// Test Module 3:
#if defined(TEST_3_ADC_SHARP_IR)
void ADC_SharpIR_Test_Module(void);          // Use to init ADC for Sharp IR sensor testing
void ADC_SharpIR_Test_Init(void);            // Use to init ADC for Sharp IR sensor testing
#endif
// Test Module 4:
#if defined(TEST_4_SPEED_CONTROLLER)
void Speed_Controller_Test_Module(void);     // Use to init Speed Controller module for testing
void PWM_Test_Speed_Changer_FSM(void);       // Use to test changing speed of motor using PWM
void Speed_Controller_Test_Init(void);       // Use to init Speed Controller module for testing
#endif
// Test Module 5:
#if defined(TEST_5_DIRECTION_CONTROLLER)
void Direction_Controller_Test_Module(void); // Use to init Direction Controller module for testing
void PWM_Test_Direction_FSM(void);           // Use to test changing direction of motor using PWM
void PWM_Test_Direction_FSM_2(void);         // Use to test changing direction of motor using PWM (updated version)
void Direction_Controller_Test_Init(void);   // Use to init Direction Controller module for testing
#endif
// Test Module 6:
#if defined(TEST_6_MODE_CONTROL)
void Mode_Control_Test_Module(void);         // Use to init Mode Control module for testing
void Object_Follower_Test(void);            // Use to test Object Follower mode in Mode Control module
void Wall_Follower_Test(void);              // Use to test Wall Follower mode in Mode Control module
void Mode_Control_Test_Init(void);           // Use to init Mode Control module for testing
#endif
// Test Module 7:
#if defined(TEST_7_QEI_ENCODER)
void QEI_Encoder_Test_Module(void);         // Use to init QEI Encoder module for testing
void QEI_Encoder_Test_Init(void);           // Use to init QEI Encoder module for testing
#endif
// Test Module 8:
#if defined(TEST_8_PID_Controller)
#endif

extern void DisableInterrupts(void);
extern void EnableInterrupts(void);
extern void WaitForInterrupt(void);

FOLLOWER_STATES State = INACTIVE; // Initial state for LED FSM test
bool switch_mode = false; // Flag to indicate mode switching in Mode Control test
int main(void){
  System_Init();

  while(1){
    // Call individual module test functions here
    #if defined(TEST_1_PLL_UART_OUT)
			PLL_UART_Test_Module();
    #endif
    #if defined(TEST_2_LED_FSM)
			LED_FSM_Test_Module();
    #endif
    #if defined(TEST_3_ADC_SHARP_IR)
      ADC_SharpIR_Test_Module();
    #endif
    #if defined(TEST_4_SPEED_CONTROLLER)
      Speed_Controller_Test_Module();
    #endif
    #if defined(TEST_5_DIRECTION_CONTROLLER)
      Direction_Controller_Test_Module();
    #endif
    #if defined(TEST_6_MODE_CONTROL)
      Mode_Control_Test_Module();
    #endif
    #if defined(TEST_7_QEI_ENCODER)
      QEI_Encoder_Test_Module();
    #endif
  }
}

void System_Init(void){
  DisableInterrupts();
  #if defined(TEST_1_PLL_UART_OUT)
  PLL_UART_Test_Init();
  #endif	
  #if defined(TEST_2_LED_FSM)
    LED_FSM_Test_Init();
  #endif	
  #if defined(TEST_3_ADC_SHARP_IR)
    ADC_SharpIR_Test_Init();
  #endif
  #if defined(TEST_4_SPEED_CONTROLLER)
    Speed_Controller_Test_Init();
  #endif	
  #if defined(TEST_5_DIRECTION_CONTROLLER)
    Direction_Controller_Test_Init();
  #endif
  #if defined(TEST_6_MODE_CONTROL)
    Mode_Control_Test_Init();
  #endif
  #if defined(TEST_7_QEI_ENCODER)
    QEI_Encoder_Test_Init();
  #endif
  EnableInterrupts();
}

// ============================================
//      MODULE TEST FUNCTION DEFINITIONS
// ============================================
// PLL Test Using UART Output:
#if defined(TEST_1_PLL_UART_OUT)
void PLL_UART_Test_Module(void){
  output_string PLL_Uart_Test_str;
  sprintf((char*)PLL_Uart_Test_str, "Hello, World! PLL test using UART output.\n\r");
  UART0_OutString(PLL_Uart_Test_str);
}
void PLL_UART_Test_Init(void) {
  UART0_Init();
  PLL_Init();
}
#endif

// Test LED FSM:
#if defined(TEST_2_LED_FSM)
void LED_FSM_Test_Module(void) {
  LED_State_Control(State); 
}

void LED_FSM_Test_Init(void) {
  PLL_Init();
  UART0_Init();
  PortF_Switch_LED_Init();
  Activate_SW_Intrpt();
}
#endif


#if defined(TEST_3_ADC_SHARP_IR)
void ADC_SharpIR_Test_Module(void) {
  // uint32_t left, center, right;
  unsigned long left, center, right;
  // ADC1_Three_Channel_InSeq2_Test(&left, &center, &right);
  ADC_In298(&center, &right, &left);
  ADC1_Three_SharpIR_Output(left, center, right);
  Variable_Delay(2);
}
void ADC_SharpIR_Test_Init(void) {
  PLL_Init();
  UART0_Init();
  PortF_Switch_LED_Init();
  PortE_Sharp_IR_Init();
  ADC_Init298(); // Initialize ADC0 for potentiometer and IR sensor testing
  // ADC1_SharpIR_Seq2_Init();
}
#endif

#if defined(TEST_4_SPEED_CONTROLLER)
void Speed_Controller_Test_Module(void) {
	LED = PURPLE;
  Variable_Delay(5);
  PWM_Test_Speed_Changer_FSM();
}
void PWM_Test_Speed_Changer_FSM(void) {
	MotorController_t motor_controller;
	LED = GREEN;
	Start_Both_Wheels();
	motor_controller = (MotorController_t){FORWARD, {SPEED_35, SPEED_35}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(20);

	motor_controller = (MotorController_t){FORWARD, {SPEED_35, SPEED_35}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(20);

	motor_controller = (MotorController_t){FORWARD, {SPEED_60, SPEED_60}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(20);
	
	motor_controller = (MotorController_t){FORWARD, {SPEED_35, SPEED_35}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(20);

	motor_controller = (MotorController_t){FORWARD, {SPEED_80, SPEED_80}};
	Run_State_Machine(&motor_controller);
	Variable_Delay(20);

	Stop_Both_Wheels();
}

void Speed_Controller_Test_Init(void) {
  PLL_Init();
  PortF_Switch_LED_Init();
  PortD_PWM_Init();
  PortB_Direction_Init();
  PWM_M1_Init();
}
#endif

#if defined(TEST_5_DIRECTION_CONTROLLER)
void Direction_Controller_Test_Module(void) {
  PWM_Test_Direction_FSM_2();
}
void PWM_Test_Direction_FSM_2(void) {
  MotorController_t motor_controller;
  LED = GREEN;
  Start_Both_Wheels();
  // Forward
  motor_controller = (MotorController_t){FORWARD, {800, 800}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(10);
  motor_controller = (MotorController_t){FORWARD, {800, 800}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(10);
  motor_controller = (MotorController_t){FORWARD, {800, 800}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(10);
  motor_controller = (MotorController_t){FORWARD, {800, 2500}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(10);
  motor_controller = (MotorController_t){FORWARD, {800, 2500}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(10);
  Stop_Both_Wheels();
}
void PWM_Test_Direction_FSM(void) {
  MotorController_t motor_controller;
  LED = GREEN;
  Start_Both_Wheels();

  // Forward
  motor_controller = (MotorController_t){FORWARD, {SPEED_35, SPEED_35}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(20);

  // Backward
  motor_controller = (MotorController_t){BACKWARD, {SPEED_35, SPEED_35}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(20);

  // Forward Left Turn
  motor_controller = (MotorController_t){LEFT, {SPEED_35, SPEED_60}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(20);

  // Forward Right Turn
  motor_controller = (MotorController_t){RIGHT, {SPEED_60, SPEED_35}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(20);

  // Backward Left Turn
  motor_controller = (MotorController_t){BACKWARD, {SPEED_35, SPEED_60}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(20);

  // Backward Right Turn
  motor_controller = (MotorController_t){BACKWARD, {SPEED_60, SPEED_35}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(20);

  // Backward Left Pivot
  motor_controller = (MotorController_t){BACKWARD, {STOP, SPEED_60}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(20);

  // Backward Right Pivot
  motor_controller = (MotorController_t){BACKWARD, {SPEED_60, STOP}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(20);

  // Stop
  motor_controller = (MotorController_t){IDLE, {STOP, STOP}};
  Run_State_Machine(&motor_controller);
  Variable_Delay(20);

  Stop_Both_Wheels();
}
void Direction_Controller_Test_Init(void) {
  PLL_Init();
  PortF_Switch_LED_Init();
  PortD_PWM_Init();
  PortB_Direction_Init();
  PWM_M1_Init();
}
#endif

#if defined(TEST_6_MODE_CONTROL)
void Mode_Control_Test_Module(void) {
  LED_State_Control(State); 
  Variable_Delay(20);
  if(switch_mode) {
    switch(State) {
      case INACTIVE:
        Stop_Both_Wheels();
        switch_mode = false; // Reset switch mode after handling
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
}         
void Object_Follower_Test(void) {
  MotorController_t motor_controller;
  bool flag;
  unsigned long left, center, right;
  ADC_In298(&center, &right, &left);
  ReadADCMedianFilter(&center, &right, &left);
  // ADC1_Three_SharpIR_Output(left, center, right);
  Variable_Delay(2);

  Start_Both_Wheels();
  static long prev_center = 0;
  long delta = prev_center - center;
  if(delta < -800) {
    flag = true; 
  } 
  prev_center = center;
  // Forward
  if(center < 2000 && flag) {
      motor_controller = (MotorController_t){FORWARD, {800, 800}};
      Run_State_Machine(&motor_controller);
      Variable_Delay(10);
  }   
  // Forward
  // motor_controller = (MotorController_t){FORWARD, {800, 800}};
  // Run_State_Machine(&motor_controller);
  // Variable_Delay(10);
  // motor_controller = (MotorController_t){FORWARD, {800, 800}};
  // Run_State_Machine(&motor_controller);
  // Variable_Delay(10);
  // motor_controller = (MotorController_t){FORWARD, {800, 800}};
  // Run_State_Machine(&motor_controller);
  // Variable_Delay(10);
  // motor_controller = (MotorController_t){FORWARD, {800, 2500}};
  // Run_State_Machine(&motor_controller);
  // Variable_Delay(10);
  // motor_controller = (MotorController_t){FORWARD, {800, 2500}};
  // Run_State_Machine(&motor_controller);
  // Variable_Delay(10);
  Stop_Both_Wheels();

  // if(readings.ir_value[0] < 2000) { // If object is close to center sensor, move forward
  //   MotorController_t motor_controller = {FORWARD, {SPEED_35, SPEED_35}};
  //   Run_State_Machine(&motor_controller);
  // } else if (readings.ir_value[1] < 2000) { // If object is close to right sensor, turn right
  //   MotorController_t motor_controller = {RIGHT, {SPEED_60, SPEED_35}};
  //   Run_State_Machine(&motor_controller);
  // } else if (readings.ir_value[2] < 2000) { // If object is close to left sensor, turn left
  //   MotorController_t motor_controller = {LEFT, {SPEED_35, SPEED_60}};
  //   Run_State_Machine(&motor_controller);
  // } else { // If no object is detected, stop
  //   Stop_Both_Wheels();
  // }
  // ADC1_Three_SharpIR_Output(readings.ir_value[2], readings.ir_value[0], readings.ir_value[1]);
}
void Wall_Follower_Test(void) {
  MotorController_t motor_controller;
  unsigned long left, center, right;
  ADC_In298(&center, &right, &left);
  ReadADCMedianFilter(&center, &right, &left);
  // ADC1_Three_SharpIR_Output(left, center, right);
  Variable_Delay(2);

  Start_Both_Wheels();
  // Forward
  if(left > 3000) {
      if(center < 3000) {
        motor_controller = (MotorController_t){FORWARD, {800, 800}};
        Run_State_Machine(&motor_controller);
        Variable_Delay(10);
    } else {
      motor_controller = (MotorController_t){RIGHT, {800, 800}};
      Run_State_Machine(&motor_controller);
      Variable_Delay(10);
    }
  }
  // motor_controller = (MotorController_t){BACKWARD, {800, 800}};
  // Run_State_Machine(&motor_controller);
  // Variable_Delay(10);
  // motor_controller = (MotorController_t){BACKWARD, {800, 800}};
  // Run_State_Machine(&motor_controller);
  // Variable_Delay(10);
  // if(readings.ir_value[1] > 2000) {   // If wall NOT in front & wall to the right
  //   if(readings.ir_value[0] < 2000) { // If NO object is close to center sensor, move forward
  //     motor_controller = (MotorController_t){FORWARD, {SPEED_60, SPEED_60}};
  //   } else if (readings.ir_value[0] > 2000) { // If object is close to center sensor, turn left
  //     motor_controller = (MotorController_t){FORWARD, {STOP, SPEED_60}};
  //   }
  //   Run_State_Machine(&motor_controller);   
  //   Variable_Delay(15);
  // } else if(readings.ir_value[1] < 2000) { // If wall NOT in front & NO wall to the right
  //   motor_controller = (MotorController_t){FORWARD, {STOP, SPEED_35}};
  //   Run_State_Machine(&motor_controller);   
  //   motor_controller = (MotorController_t){FORWARD, {SPEED_35, SPEED_35}};
  //   Run_State_Machine(&motor_controller);   
  //   Variable_Delay(15);
  // }
  
  // if(readings.ir_value[2] > 2000) { // If wall NOT in front & wall to the left
  //   if(readings.ir_value[0] < 2000) { // If NO object is close to center sensor, move forward
  //     motor_controller = (MotorController_t){FORWARD, {SPEED_60, SPEED_60}};
  //   } else if (readings.ir_value[0] > 2000) { // If object is close to center sensor, turn left
  //     motor_controller = (MotorController_t){FORWARD, {SPEED_60, STOP}};
  //   }
  //   Run_State_Machine(&motor_controller);   
  //   Variable_Delay(15);
  // } else if (readings.ir_value[2] < 2000) {
  //   motor_controller = (MotorController_t){FORWARD, {SPEED_35, STOP}};
  //   Run_State_Machine(&motor_controller);   
  //   motor_controller = (MotorController_t){FORWARD, {SPEED_35, SPEED_35}};
  //   Run_State_Machine(&motor_controller);   
  // } else { // If no wall is detected, stop
  Stop_Both_Wheels();
  // }
}
void Mode_Control_Test_Init(void) {
  PLL_Init();
  UART0_Init();
  // Init LED:
  PortF_Switch_LED_Init();
  Activate_SW_Intrpt();
  // Init ADC:
  PortE_Sharp_IR_Init();
  // ADC1_SharpIR_Seq2_Init();
  ADC_Init298(); // Initialize ADC0 for potentiometer and IR sensor testing
  // Init Motors:
  PortD_PWM_Init();
  PortB_Direction_Init();
  PWM_M1_Init();
}
#endif

#if defined(TEST_7_QEI_ENCODER)
void QEI_Encoder_Test_Module(void) {
  output_string encoder_value_str;
  static uint32_t last_pos = 0;
  uint32_t pos = QEI0_Get_Position();
  uint8_t dir  = QEI0_Get_Direction();
  uint32_t delta = pos - last_pos;
  if(delta > 0) LED = GREEN; // forward
  if(delta < 0) LED = RED;   // reverse
  last_pos = pos;

  sprintf((char*)encoder_value_str, "QEI0 Position: %d, Direction: %d, Last: %d\n\r", pos, dir, last_pos);
  UART0_OutString(encoder_value_str);
}
void QEI_Encoder_Test_Init(void) {
  // Init PLL:
  PLL_Init();
  // Init UART:
  UART0_Init();
  // Init LED:
  PortF_Switch_LED_Init();
  Activate_SW_Intrpt();
  // QEI Init:
  QEI0_PortD_Init();
  QEI1_PortC_Init();
  QEIM0_Motor_1_Init();
  // QEIM1_Motor_2_Init();
}
#endif

void GPIOPortF_Handler(void) {
  Simple_Btn_Debounce();
  #if defined(TEST_2_LED_FSM)
    LED_State_Toggle_Handler(&State); // Note replace with GPIOPortF_Handler()
    Variable_Delay(5);
  #endif
  #if defined(TEST_6_MODE_CONTROL)
    LED_State_Toggle_Handler(&State); // Note replace with GPIOPortF_Handler()
    Variable_Delay(5);
  #endif
  LED_State_Control(State); 
  switch_mode = true;
  SW_Intrpt_Clear();
}