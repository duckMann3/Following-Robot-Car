# Step 3 – Module Testing Report

## Module-Level Traceability Table

| Requirements                    | Module                       | Test Case  | Evidence               |
|---------------------------------|------------------------------|------------|------------------------|
| Mode 1: Maintain 20 cm distance | object_follower + sensor     | TC-M1-01   | `/evidence/`           |
| Emergency stop (<10 cm)         | object_follower + sensor     | TC-SAFE-02 | `/evidence/`           |
| Motor speed control (0 - 100%)  | PWM_Test_Speed_Changer_FSM() | MOD-TC-007 | `/evidence/MOD-TC-007` |
| Mode switching (SW1/SW2)        | Mode_Control_Test_Module()   | MOD-TC-011 | `/evidence/MOD-TC-011` |
| Wall following behavior         | wall_follower + sensor       | TC-M2-005  | `/evidence/`           |

## Module Test Results

### Normal Test Cases

| Normal Test Cases                                     | Responsible Module | Module Test Evidence |
|-------------------------------------------------------|--------------------|----------------------|
| Initialize PLL to 40Mhz                               | ModuleTest.c: PLL_UART_Test_Init() | `/evidence/MOD-TC-001.md` |
| UART prints to serial terminal                        | ModuleTest.C: PLL_UART_Test_Module() | `/evidence/MOD-TC-001.md` |
| Change LED based on current state                     | ModuleTest.c: LED_FSM_Test_Module() | `/evidence/MOD-TC-003.md` |
| Change state based on switch press                    | ModuleTest.c: LED_FSM_Test_Module()            | `/evidence/MOD-TC-003.md` |
| Take input from 3 ADC sensor channels                 | ModuleTest.c: ADC_SharpIR_Test_Init()       | `/evidence/MOD-TC-004.md` |
| Print ADC output to terminal                          | ModuleTest.c: ADC_SharpIR_Test_Module()      | `/evidence/MOD-TC-005.md` |
| Change the speed of each motor through FSM            | ModuleTest.c: PWM_Test_Speed_Changer_FSM()          | `/evidence/MOD-TC-007.md` |
| Go through each speed state                           | ModuleTest.c: PWM_Test_Speed_Changer_FSM()          | `/evidence/MOD-TC-007.md` |
| Show different movement states of the motors          | ModuleTest.c: PWM_Test_Direction_FSM()        | `/evidence/MOD-TC-009.md` |
| Go through the different FSM states for motor control | ModuleTest.c: PWM_Test_Direction_FSM()         | `/evidence/MOD-TC_009.md` |
| Switch case statement for different mode states       | ModuleTest.c: Mode_Control_Test_Module()       | `/evidence/MOD-TC-011.md` |
| Change state based on initial_state value             | ModuleTest.c: Mode_Control_Test_Module()      | `/evidence/MOD-TC-011.md` |

### Edge Case Tests

| Edge Test Cases                      | Responsible Module | Module Test Evidence      |
|--------------------------------------|--------------------|---------------------------|
| Configured improper initialization   | ModuleTest.c: PLL_UART_Test_Init()           | `/evidence/MOD-TC-001.md`    |
| Default to STOP_MOTOR LED state      | ModuleTest.c: LED_FSM_Test_Module()            | `/evidence/MOD-TC-003.md`    |
| No readings on Sharp IR sensor       | ModuleTest.c: ADC_SharpIR_Test_Module()       | `/evidence/MOD-TC-005.md` |
| FSM doesn't go through each speed    | ModuleTest.c: PWM_Test_Speed_Changer_FSM()         | `/evidence/MOD-TC-007.md`    |
| FSM doesn't go through each movement | ModuleTest.c: PWM_Test_Direction_FSM()        | `/evidence/MOD-TC-009.md`    |
| Default to Stop_Both_Wheels() state  | ModuleTest.c: Mode_Control_Test_Module()       | `/evidence/MOD-TC-011.md`    |
