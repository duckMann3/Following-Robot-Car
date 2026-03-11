# Step 3 – Module Testing Report

## Module-Level Traceability Table
| Requirement                                                                                   | Responsible Module                     | Module Test Evidence |
|-----------------------------------------------------------------------------------------------|----------------------------------------|----------------------|
| RQ-03: Initialize PWM                                                                         | PWM_Duty_Cycle_Control(): ModuleTest.c |                      |
| RQ-04: Initialize ADC                                                                         | ADC_Sharp_IR_Test_Init(): ModuleTest.c |                      |
| RQ-05: INITIAL STATE Robot starts in INACTIVE STATE  (LED RED) & MOTORS OFF. Switch Functions | LED_State_Control(): ModuleTest.c      |                      |
| RQ-06: Switch 1 (PF4): Toggle Activate / Deactivate                                           | LED_Test_Init(): ModuleTest.c          |                      |
| RQ-07: Switch 2 (PF0): Toggle Mode (only when active)                                         | LED_Test_Init(): ModuleTest.c          |                      |

## Module Test Results

### Normal Test Cases

PLL:
- Print to UART (UART controlled by PLL clock)

GPIO:
- 

ADC:
- Take samples from 3 channels interfaces with a sharp IR sensor 

PWM:
- Duty cycle control

Motor Control:
- Go through the different FSM states for motor control ()

Mode Control:
- State switching logic



### Edge Case Tests
