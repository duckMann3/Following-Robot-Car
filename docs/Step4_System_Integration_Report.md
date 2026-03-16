# Step 4 – System Integration & Verification

## What You Must Do:
- [ ] Implement all required features & integrate features in `main.c`
- [X] Document integration order & reasoning
- [X] Create Final Call Graph
- [X] Create a Final Data Flow Diagram
- [ ] Perform at least one robust test
- [X] Write 3-5 CER (Claim-Evidence-Reasoning) entries
- [ ] Store evidence in `evidence/Step4_Robustness/`
## Integration Order
1. `drivers/`: GPIO, Timers, & UART
	- **GPIO:** The first peripheral that we integrated was GPIO, specifically PortF for the on-board switches (PF4 & PF0) & LEDs (PF3-1). We also initialized the interrupts for the switches here too in single, falling edge trigger mode. We chose to set up GPIOs first because it was the easiest to implement then test immediately.
    - **Timers:** Next, setting up the system clock and timers were the easiest, such as PLL and any busy wait or variable delays used for simple timing checks. This was implemented next, because we wanted to write tests next using UART.
	- **UART:** Finally, for the first part of driver initialization, we wrote UART. The purpose of this was to print out the ADC values in order to check them progressively, instead of using a hardware debugger or logic analyzer. Using such tools can be inaccurate or tedious to set up and troubleshoot. UART became our final test to check if both PLL and the switches were working properly using visual, serial output. 
2. `drivers`/: ADC & PWM
	- **PWM:** After finishing the initial drivers, we moved on to PWM. We chose this to implement first because it was the next easiest peripheral to implemented following the lectures in class. In the corresponding PWM files, we used Module 1, Generators 0 and 1. Also, we wrote the basic commands for stopping, starting, and turning left/right for the Romi Chassis. These functions are in the drivers folder because they modify registers, which aligns with design details recommended in the lecture on embedded systems design that features design patterns like encapsulation and OOP principles.
    - **ADC:** ADC was by far the most challenging to operate, but UART made testing smoother. In the ADC files, we initialized the ADC Module 1 for Channels 0, 1, and 2 using Sample Sequencer 2. This was the final driver we implemented due to its complexity, and the fact that it was the last topic we covered thus far.
3. `drivers/`: QEI - Quadrature Encoder Interface (Extraneous)
	- **QEI:** This is labeled extraneous, because we wanted to implement something extra for more precise motor control. Considering that QEI is in similar robot design, such as Micromouse, we wanted to give this peripheral a shot. So, we decided to implement QEI, which is used in conjunction with the Romi Chassis's on-board motor encoders. The purpose of QEI is to create a feedback loop (more specifically a PID controller) that would take in the readings of QEI (i.e: velocity and direction) and adjust PWM. The hope is to create a smooth controller system in conjunction with ADC and PWM for smooth turns, straight direction control, and sharper turns. 
4. `modules/`: LED FSM, Motor Controller & IR Sensor
	- **LED FSM:** In modules, this was implemented first, because again, LEDs and switches are the easiest to debug and work with. In summary, our design handles both the state of the object/wall follower robot as well as the LED output. An additional UART output function was used to test if LED failed.
	 - **Motor Controller:** Next, we implemented motor controller, which has functions that are used to manipulate the speed and direction of the robot. Also, `typedef enum` and `typedef struct` are declared in the header files to further abstract our design through encapsulation. The purpose is to improve code readability and maximize code prediction when debugging.
	- **IR Sensor:** This file contains sharp IR sensor reading functions as well as implementation for several filters (FIR, IIR, and moving median). This was our final implementation because it was the most difficult and complex to debug.

## Final Call Graph
![Call Graph](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step4-system-integration/img/call_graph.png)
## Final Data Flow Diagram
![Data Flow Graph](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step4-system-integration/img/data_flow_graph.png)
## System-Level Traceability Table

| Requirement                                                                | System Test Method | Evidence                                    | Pass/Fail |
|----------------------------------------------------------------------------|--------------------|---------------------------------------------|-----------|
| System should go through different speed states depending on ADC input     | PWM Speed Test     | `/evidence/Step3_ModuleTests/MOD-TC-009.md` | PASS      |
| System should take input for 3 channels and change state depending on mode  | Mode Control Test  | `/evidence/Step3_ModuleTests/MOD-TC-011.md` | PASS      |
| System should change LED color based off of the current state in each mode | LED FSM Test       | `/evidence/Step3_ModuleTests/MOD-TC-003.md` | PASS      |

## CER Lite

| Claim                                                  | Evidence                                                                                                                                                                                                  | Reasoning                                                                                               |
|--------------------------------------------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|---------------------------------------------------------------------------------------------------------|
| System meets response time requirements                | [UART Test](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step3-module-testing/evidence/Step3_ModuleTests/MOD-TC-001.md)                        | The UART print to terminal shows successful initialization of PLL to 40Mhz.                             |
| ADC takes 3 channel input from 3 sharp IR sensors      | [3 Channel Sharp IR Visualization](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step3-module-testing/evidence/Step3_ModuleTests/MOD-TC-004.md) | This plot updates with the 3 channel ADC input.                                                         |
| Able to change the on-board LED based on current state | [LED FSM Test](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step3-module-testing/evidence/Step3_ModuleTests/MOD-TC-003.md)                     | This test shows a change in state, based on switch input, that changes the color of the LED.            |
| Able to change direction based on ADC input            | [Mode Control Test](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step3-module-testing/evidence/Step3_ModuleTests/MOD-TC-011.md)                | We need the robot to change FSM states based on the 3-channel input from the ADC, this test shows this. |

## Robustness Test Description
`evidence/Step4_Robustness/ROB-01_Sensor_Const_Val.md`: Our one and only robustness test for the time being is when one or more of the sharp IR sensors read a constant 0. This test was done via fault injection as we pulled the right sharp IR sensor at a constant value of 0, then simulated INACTIVE Mode to demonstrate what the logic would look like assuming one of the IR sensors became faulty. This being our only test is because we were not able to implement the entire system to test other potential issues, such as dynamic sensor reading errors (i.e: losing the wall during wall follower mode). 
## AI Verification Summary
AI usage during this stage was very minimal, and so we decided not to record this one and only usage case in our AI Usage Log. The only instance we used AI was for ADC debugging and comparison, which was done by David for Step 4, test method and integration of ADC. The issue we encountered as that our ADC1 wasn't working, but when we tried ADC0 from ADC3Sample zip it worked. However, we rejected the AI's proposed solution. 
