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

| Normal Test Cases                                     | Responsible Module | Module Test Evidence |
|-------------------------------------------------------|--------------------|----------------------|
| Initialize PLL to 40Mhz                               | ModuleTest.c: PLL_UART_Test_Init() | `/evidence/MOD-TC-001` |
| UART prints to serial terminal                        | ModuleTest.C: PLL_UART_Test_Module() | `/evidence/MOD-TC-002` |
| Change LED based on current state                     | ModuleTest.c: LED_FSM_Test_Module() | `/evidence/MOD-TC-003` |
| Change state based on switch press                    | ModuleTest.c: LED_FSM_Test_Module()            | `/evidence/MOD-TC-004` |
| Take input from 3 ADC sensor channels                 | ModuleTest.c: ADC_SharpIR_Test_Init()       | `/evidence/MOD-TC-005.md` |
| Print ADC output to terminal                          | ModuleTest.c: ADC_SharpIR_Test_Module()      | `/evidence/MOD-TC-005.md` |
| Change the speed of each motor through FSM            | ModuleTest.c: PWM_Test_Speed_Changer_FSM()          | `/evidence/MOD-TC-007` |
| Go through each speed state                           | ModuleTest.c: PWM_Test_Speed_Changer_FSM()          | `/evidence/MOD-TC-008` |
| Show different movement states of the motors          | ModuleTest.c: PWM_Test_Direction_FSM()        | `/evidence/MOD-TC-009` |
| Go through the different FSM states for motor control | ModuleTest.c: PWM_Test_Direction_FSM()         | `/evidence/MOD-TC_010` |
| Switch case statement for different mode states       | ModuleTest.c: Mode_Control_Test_Module()       | `/evidence/MOD-TC-011` |
| Change state based on initial_state value             | ModuleTest.c: Mode_Control_Test_Module()      | `/evidence/MOD-TC-012` |

### Edge Case Tests

| Edge Test Cases                      | Responsible Module | Module Test Evidence      |
|--------------------------------------|--------------------|---------------------------|
| Configured improper initialization   | ModuleTest.c: PLL_UART_Test_Init()           | `/evidence/MOD-TC-001`    |
| Default to STOP_MOTOR LED state      | ModuleTest.c: LED_FSM_Test_Module()            | `/evidence/MOD-TC-002`    |
| No readings on Sharp IR sensor       | ModuleTest.c: ADC_SharpIR_Test_Module()       | `/evidence/MOD-TC-005.md` |
| FSM doesn't go through each speed    | ModuleTest.c: PWM_Test_Speed_Changer_FSM()         | `/evidence/MOD-TC-004`    |
| FSM doesn't go through each movement | ModuleTest.c: PWM_Test_Direction_FSM()        | `/evidence/MOD-TC-005`    |
| Default to Stop_Both_Wheels() state  | ModuleTest.c: Mode_Control_Test_Module()       | `/evidence/MOD-TC-006`    |
