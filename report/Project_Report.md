<div align="center">
  
# Project Report  
---

<img width="770" height="717" alt="image" src="https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step5-final-demo/img/csulb_seal.png" />

California State University, Long Beach 

Department of Computer Engineering & Computer Science  

**Project Title: Obstacle and Wall Following Robot**  
**Course:** CECS 347 - Embedded Systems (II)  
**Project Number: 2**  
**Team Number: 11**  
**Instructor: Min He**  
**Submission Date: 03/25/26**  
**Team Members: David Ca & Jonathan Fuentes**  

</div>
---

# Table of Contents

*(Generate automatically if exporting to PDF)*

---

# 1. Introduction

## 1.1 Project Objective

The objective of this project is to give us an understanding of how to initialize ADC, hardware PWM, UART, and motor control using PWM while also reinforcing our knowledge of embedded system design and software development processes. This project is also a way for us to apply the knowledge that we have from previous projects (GPIO initialization, interrupts, PLL) to maintain our knowledge of those concepts.

## 1.2 System Overview

Our following robot starts in an initial INACTIVE state where the LED is RED. While inactive, the toggle switch for the mode control (PF0) would have no effect on the system. To activate the robot, you would press the onboard switch button (PF4) which would then activate the robot and put it to a default state of object follower mode. In this state the LED output would be BLUE. Before the change in state, the system performs 10 consecutive sensor readings before changing its behavior. In the object follower mode the following car maintains a distance of 20cm to the object, and is able to move forward, backward, and also pivot when the object is moving either left or right. It will also be able to stop if the object stops and stop when the object is out of range. If the object is closer than 10cm in front of the robot, the robot will also transition to an inactive state. Once you press the onboard mode toggle switch (PF0), while the system is in the object follower mode, you would then transition to the wall follower mode, and the LED output would be GREEN. In the wall follower mode the robot would detect a wall on either the left, right or in front of it. It would determine the best possible method to move along the wall, while maintaining a safe distance. This would work in both the left or right directions depending on the flag that is set in software.

---

# 2. Requirements & Constraints

## 2.1 Functional Requirements

### Initialization & General Requirements
- RQ-01: Battery pack with 6 AA batteries.
- RQ-02: Interface 3 IR Sensors
- RQ-03: Initialize PWM
- RQ-04: Initialize ADC
- RQ-05: INITIAL STATE Robot starts in INACTIVE STATE
### Switch Functions
- RQ-06: Switch 1 (PF4): Toggle Activate / Deactivate
- RQ-07: Switch 2 (PF0): Toggle Mode (only when active)
- RQ-08: Pressing Switch 2 while inactive has NO EFFECT
- RQ-09: When activated, or when switching modes, the robot performs **10 consecutive sensor readings** before executing behavior.
### Mode 1 - Object Follower
- RQ-10: Maintain a fixed distance of 20 cm from object in front.
- RQ-11: Move forward if object moves forward.
- RQ-12: Move backward if object moves backward.
- RQ-13: Turn left if object turns left, including forward & backwards.
- RQ-14: Turn right if object turns right, including forward & backward.
- RQ-15: Stop if object stops.
- RQ-16: Stop if object is out of range.
- RQ-17: **Emergency Stop Condition**: If an object is placed closer than 10 cm in front, the robot stops and transitions to INACTIVE_STATE (LED RED).
### Mode 2 - Wall Follower
- RQ-18: Follow a wall while maintaining a safe distance (10 cm).
- RQ-19: Detect whether a wall is closer on the left or right.
- RQ-20: Follow one wall (right wall).
- RQ-21: Does not touch any wall or obstacle.
- RQ-22: **Emergency Stop Condition**: If an object is placed closer than 10 cm, the robot stops and transitions to INACTIVE_STATE.
## 2.2 Design & Hardware Constraints

### Hardware Constraints
- CN-01: **ADC0 Sample Sequencers 2 and 3** may **NOT** be used.
### Timing Constraints
- CN-02: The system clock must operate between **16 MHz and 80 MHz**.
### Safety Constraints
- CN-03: The robot must **stop immediately** if an object is closer than **10 cm**.  
- CN-04: Disconnect external power supply from Launchpad VBUS pin when debugging or downloading code.  
- CN-05: Maintain a safe distance from the wall (10cm).

---

# 3. Design Alternatives & Architecture

## 3.1 Design Alternative A

Our plan for solution A is to use a clock of 40Mhz using PLL, using SS2 for ADC1, using GPTM Timer trigger as our trigger mode for the ADC, and hardware PWM with the PWMM1 Generator 1 and 0. Our software implementation would be to use an FSM to represent the different states that we could be in for object follower mode, wall follower mode, and for the LEDs and motor control respectively. 

### Hardware Plan
Different GPIO pin assignments, different PWM module choices, different ADC choices.

- ***System Clock:*** 40 MHz
- ***ADC:***  
    - **ADC Module:** ADC1  
    - ***Sample Sequencer:*** SS2 (multi-step sequencer)  
    - ***ADC Inputs & Pins:***  
        - **AIN0:** PE3 (SIS 3)  
        - **AIN1:** PE2 (SIS 2)  
        - **AIN2:** PE1 (SIS 0)  
    - ***Trigger Mode: GPTM Timer Trigger:***  
        - Fixed control period for repeated sampling  
        - **Timer0A:** PB6  
    - ***Sampling Rate:*** 125 ksps  
- ***PWM:***  
    - ***PWM Block:*** Module 1, Generator 0 & 1  
    - **M1PWM0:** PD0  
    - **M1PWM1:** PD1  
    - ***Frequency:*** 10-20 kHz (pick a range during testing)  
    - ***Duty Cycles:*** This will be independent per motor (i.e: one motor could be faster than the other). This must be tested.  
        - Write different compare values (CMPA/CMPB) while sharing the same LOAD/period.  
- ***Power Board:***  
    - DIR Left: PC0  
    - DIR Right: PC1  
### Software Implementation Method
FSM states: Inactive (RED), Object Follower (BLUE), Wall Follower (GREEN)  
- Control update happens at each ADC completion ISR:  
    1. Read 3-sample FIFO from SS2  
    2. Compute error terms (Mode 1 or Mode 2)  
    3. Compute control outputs  
    4. Update duty cycles for PD0/PD1 and direction pins (adjust for desired movement)  
### Risks & Tradeoffs
The risks for this module is that we are using is that it might be difficult to implement the FSM states for both object and wall follower modes since there are going to be a lot of edge cases that we would have to handle in our code. Deciding what to do with the motor control for these states might be difficult to determine. The tradeoffs is that we would also be losing out on QEI which helps move our motors in a straight direction based on feedback. If we don't implement something like this, it could lead to weird behavior with our motors, and could also lose the ability for the motors to correct themselves and potentially change states early or later than expected.

---

## 3.2 Design Alternative B
Our plan for solution B is to demonstrate different hardware architecture and to test how our design can be improved with other configuration for ADC and PWM. This design is riskier because of more pin muxing and interrupts. We will be using SS3 too, which could lead to staggered sensor updates.
### Hardware Plan
*Different GPIO pin assignments, different PWM module choices, different ADC choices.*  
- ***System Clock:*** 40 MHz  
- ***ADC:***  
    - **ADC Module:** ADC1  
    - ***Sample Sequencer:*** SS3 (single-step sequencer)  
    - ***ADC Inputs & Pins:***  
        - **AIN0:** PE3 (SIS 3)  
        - **AIN1:** PE2 (SIS 2)  
        - **AIN2:** PE1 (SIS 0)  
    - ***Trigger Mode: Software Triggered:***  
        - Loop Iteration 1: SS3 samples AIN0  
        - Loop Iteration 2: SS3 samples AIN1  
        - Loop Iteration 3: SS3 samples AIN2  
    - ***Sampling Rate:*** 125 ksps  
- ***PWM:***  
    - ***PWM Block:*** Module 0, Generator 2 and 3  
    - **M0PWM2:** PB4  
    - **M0PWM3:** PB5  
    - ***Frequency:*** 10-20 kHz (pick a range during testing)  
    - ***Duty Cycles:*** This will be independent per motor (i.e: one motor could be faster tahn the other). This must be tested.  
        - Write different compare values (CMPA/CMPB) while sharing the same LOAD/period.  
- ***Power Board:***  
    - DIR Left: PA6  
    - DIR Right: PA7  
- ***Motor Encoder:***  
    - Use both Quadrature Encoder Interface (QEI) Modules:  
        - ELA: PD6  
        - ELB: PD7  
        - ERA: PC5  
        - ERB: PC6  
### Software Implementation Method
- "If-Statement" behavior:  
    - Poll or trigger ADC sample  
    - Update whichever sensor reading is available  
    - If Mode 1: Apply object-follow decisions  
    - If Mode 2: Apply wall-follow decisions  
    - Update PWM +DIR pins  
- Encoders may still use interrupts, but our main decision logic is polling-driven.  
### Risks & Tradeoffs
The risk for this system is that polling is a lot slower than using interrupts for the control logic. This can lead to weird or slow behavior with our system. The tradeoff for this system is that we are using the SS3 sequencer which only supports a maximum of 1 sample per reading which is not ideal for our 3 sensor inputs.

---

## 3.3 Design Comparison Table
| Criteria                                                                                                                     | Design A                 | Design B                 |
| ---------------------------------------------------------------------------------------------------------------------------- | ------------------------ | ------------------------ |
| System Clock: PLL is required to set system clock to be greater than 16 MHz and less than 80MHz using external clock source. | PLL set to 40Mhz         | PLL set to 40Mhz         |
| ADC: ADC0 sample sequencers 2 & 3 are not allowed                                                                            | ADC1 SS2                 | ADC1 SS3                 |
| Sampling Rate                                                                                                                | 125 ksps                 | 125 ksps                 |
| ADC Trigger Mode                                                                                                             | GPTM Timer Triggered     | Software Triggered       |
| PWM: PWM module 0 generator 0 is not allowed                                                                                 | Module 1 Generator 1 & 2 | Module 0 Generator 2 & 3 |
| PWM Frequency                                                                                                                | 20 kHz                   | 20 kHz                   |
| DIR pin assignments                                                                                                          | PC0, PC1                 | PA6, PA7                 |
| Software Implementation                                                                                                      | FSM states               | Polling                  |
---

## 3.4 Final Design Selection & Justification

We decided to go with a mix of Design Option A & B. The main difference is in the timing for the ADC trigger mode and also the motor control. This is mainly because we wanted to utilize the quadrature encoder from the Design B to help our motors move in a straight direction, with the GPTM trigger from Design A. Using QEI is especially important given that we are using a proportional closed control loop to get feedback on wheel position and correctly adjust the speed of our motors. 

---

# 4. System Architecture
To discuss the system design architecture, our solution for both Wall & Object Follower has evolved a lot over time. In the end, we considered a design that utilizes a combination of Finite State Machines, an event checker, flags, and two main controllers (motor and proportional or proportional-derivative controllers). Focusing on Object Follower, the design was meant to be extremely modular in that the function called in `main.c` only contains three sub-functions, that being the event detector function, FSM updater, and a function that runs the motor controller. The purpose of this design is to maintain readability and to keep track of state changes. For example, within the events function, it reads the ADC values from the IR sensors, then it determines what event should be detected, it then stores the corresponding state and returns it. With the updated state, this is passed into the FSM updater, which then changes the state of the object follower's turn direction. The FSM also updates the motor's speed, which is controlled by a "P Controller". This P (or Proportional) Controller, is used to adjust the speed of the wheels based on a setpoint which is initialized at the beginning of the object follower's function. This setpoint is used to measure the error between where the car **should be** (the setpoint) versus where it actually is (`setpoint` - `adc_measure`). So, if it was too close to the object, the car should change states to `BACKWARD` and move back at an appropriate speed rate. If the car is too far from the object, the opposite would happen. This sums up the object follower behavior as being a reactive, state driven design. Comparatively, the wall follower's design is very, very similar. It also has three key functions: an event detector, an FSM updater, and run motor control. The difference here is how the event is detected, additional flags, and additionals changes to the controller (AKA the PD Controller). Starting off, the event that cause the states to change in our FSM is whether or not a wall is detected. The event function sets a flag once. This flag helps to determine if the wall follower has first, found a wall, and second if it needs to perform a "U-turn", essentially rounding the edge of a wall before finding it again. Otherwise, the wall follower stays still, or simply moves forward (depending on if a wall was detected in the initial state). Furthermore, the wall follower FSM function controls the motor's direction and speed adjustments very similar to how object follower works. The two distinct changes in wall follower's FSM is that it has operations that help the car complete the "U-turn", and it also uses a PD (or Proportional-Derivative) Controller. First, the U-turn mechanism is essentially a timed system, where once the car loses both walls (i.e: there are no walls in the front or the right/left of the car), it will move forward at a set speed, then make a sharp left/right after x amount of ticks. The ticks are determined by how fast the car is moving, however. So, if the car is moving slowly, the tick rate has to be slower to avoid collision with the wall. Else, if the car is moving at a fast speed, it has to round the corner fast, thus a shorter tick speed. Finally, the PD Controller. This design is based on the Proportional Controller from Object Follower, but this time it adds a Derivative aspect. The Derivative portion prevents the controller from overshooting. For example, say we have a working P Controller already, and say that the car rounds the corner and prepares for a U-turn. During the time that the car must find the wall, there will be major error readings between where the car **should be** (the setpoint) and where the car actually is. This results in a large error, and so a large correction that causes the car to overshoot during wall finding mode (AKA U-turn) or just after the car finds a wall. In comes Derivative, which essentially tracks the previous error, takes the difference between previous error and the current error, then adds that to the final control output. Problem solved!

## 4.1 Block Diagram
![Block Diagram](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step5-final-demo/img/block_diagram.png)
## 4.2 Module Decomposition

#### IRSensor.c / IRSensor.h 
This module implements the logic for the median filter function that will be used on our ADC values to reduce noise.
#### LED_FSM.c / LED_FSM.h
This module implements the module test functions and logic for the LED_FSM module. This includes writing to the PC terminal when it changes the LED state and also implementing the LED state toggle logic.
#### Motor_Controller.c / Motor_Controller.h
This module is initializes the pins for the motor control. The logic for the control is handled in our main.c file.
#### PID_Controller.c / PID_Controller.h
This module is responsible for implementing the PID control loop logic. We are only using the proportional control output for our system.

## 4.3 Call Graph
![Call Graph](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step4-system-integration/img/call_graph.png)

## 4.4 Data Flow Diagram
![Data Flow Graph](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step4-system-integration/img/data_flow_graph.png)

## 4.5 Software Flowchart
![Software Flowchart](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step5-final-demo/img/software_flowchart.png)

---

# 5. Module Implementation & Testing

## 5.1 Module List and Responsibility

#### PLL_UART
The PLL_UART module is responsible for initializing the PLL clock frequency to 40Mhz. This is the frequency that we decided to go with since it's between the range of 16Mhz - 80Mhz that is required from the hardware specifications. 
#### LED_FSM
The LED_FSM module is responsible for setting the different onboard LED states that we could be in dependant on the button press from PF0 and PF4 respectively. From the requirements, the robot should start in an inactive state of RED and then when you toggle the activation switch (PF0) it should default to the object follower mode and output BLUE. When the mode toggle switch is pressed (PF4) the robot should go into the Wall Follower mode state and output GREEN.
#### ADC_SHARP_IR
The ADC_SHARP_IR module is responsible for taking in Sharp IR readings from all 3 of
#### SPEED_CONTROLLER
The SPEED_CONTROLLER module is responsible for changing the speed of the motor based on a certain state.
#### DIRECTION_CONTROLLER
The DIRECTION_CONTROLLER module is responsible for simulating the different directions the motor would be going in depending on the state that it is in.
#### MODE_CONTROL
The MODE_CONTROL module is responsible for simulating how the mode control toggle works between the two different modes which are Wall Follower and Object Follower respectively. 

## 5.2 Module Test Strategy

#### PLL_UART
In our module test for PLL_UART we decided to initialize the PLL output to 40Mhz and then use that clock frequency to output to the serial terminal on our computer via UART0 and print out the message "Hello, World! PLL test using UART output.\n\r" with a baud rate of 115200. This would provide us sufficient evidence that UART and PLL have been configured properly.
#### LED_FSM
In our module test for LED_FSM we just decided to go through all of the LED states with an onboard switches used for activation and mode toggle (PF4 and PF0). This would simulate how the LEDs should work, when we were to press the onboard switches to activate/toggle or change modes.
#### ADC_SHARP_IR
In our module test for ADC_SHARP_IR we decided to take input from the 3 ADC sensors, plot the different sensor readings to a graph using a Python script, and then also print out the raw values from the ADC to the serial terminal on our PC using the earlier UART initialization. This proved that we were able to read from 3 different ADC channels using the SS2.
#### SPEED_CONTROLLER
In our module test for SPEED_CONTROLLER we decided to simulate different speed on both of the motors. This would simulate the different speeds of the motors at different states. 
#### DIRECTION_CONTROLLER
In our module test for DIRECTION_CONTROLLER we decided to simulate all of the different directions the motor could be in, dependant on the state, and called them in order, to simulate all of them using the romi chassis.
#### MODE_CONTROL
In our module test for MODE_CONTROL we decided to test the switching between the different modes using a switch case statement and using the mode toggle switch (PF0). We then decided to also test the logic for both of those modules.

## 5.3 Module Test Summary Table
| Module               | Test ID  | Test Type                                                               | Evidence Reference        |
| -------------------- | -------- | ----------------------------------------------------------------------- | ------------------------- |
| PLL_UART             | TC-M1-01 | Normal Test Case: Initialize PLL to 40Mhz.                              | `/evidence/MOD-TC-001.md` |
| PLL_UART             | TC-M1-02 | Edge Test Case: Configured improper initialziation                      | `/evidence/MOD-TC-001.md` |
| PLL_UART             | TC-M1-03 | Normal Test Case: UART prints to serial terminal.                       | `/evidence/MOD-TC-001.md` |
| LED_FSM              | TC-M2-01 | Normal Test Case: Change LED based on current state.                    | `/evidence/MOD-TC-003.md` |
| LED_FSM              | TC-M2-02 | Normal Test Case: Change state based on switch press.                   | `/evidence/MOD-TC-003.md` |
| LED_FSM              | TC-M2-03 | Edge Test Case: Default to STOP_MOTOR LED state                         | `/evidence/MOD-TC-003.md` |
| ADC_SHARP_IR         | TC-M3-01 | Normal Test Case: Take input from 3 ADC sensor channels                 | `/evidence/MOD-TC-004.md` |
| ADC_SHARP_IR         | TC-M3-02 | Normal Test Case: Print ADC output to terminal                          | `/evidence/MOD-TC-005.md` |
| ADC_SHARP_IR         | TC-M3-03 | Edge Test Case: No readings on Sharp IR sensor                          | `/evidence/MOD-TC-005.md` |
| SPEED_CONTROLLER     | TC-M4-01 | Normal Test Case: Change the speed of each motor through FSM            | `/evidence/MOD-TC-007.md` |
| SPEED_CONTROLLER     | TC-M4-02 | Normal Test Case: Go through each speed state                           | `/evidence/MOD-TC-007.md` |
| SPEED_CONTROLLER     | TC-M4-03 | Edge Test Case: FSM doesn't go through each speed state                 | `/evidence/MOD-TC-007.md` |
| DIRECTION_CONTROLLER | TC-M5-01 | Normal Test Case: Show different movement states of the motors          | `/evidence/MOD-TC-009.md` |
| DIRECTION_CONTROLLER | TC-M5-02 | Normal Test Case: Go through all different FSM states for motor control | `/evidence/MOD-TC_009.md` |
| DIRECTION_CONTROLLER | TC-M5-03 | Edge Test Case: FSM doesn't go through each direction state             | `/evidence/MOD-TC_009.md` |
| MODE_CONTROL         | TC-M6-01 | Normal Test Case: Switch case statement for different mode states       | `/evidence/MOD-TC-011.md` |
| MODE_CONTROL         | TC-M6-02 | Normal Test Case: Change state based on initial_state value             | `/evidence/MOD-TC-011.md` |
| MODE_CONTROL         | TC-M6-03 | Edge Test Case: Default to Stop_Both_Wheels() state                     | `/evidence/MOD-TC-011.md` |
## 5.4 Team Assignment
| Test Case                                             | Test Type | Responsibility |
| ----------------------------------------------------- | --------- | -------------- |
| Initialize PLL to 40Mhz                               | Normal    | Jonathan       |
| UART prints to serial terminal                        | Normal    | Jonathan       |
| Change LED based on current state                     | Normal    | David          |
| Print ADC output to terminal                          | Normal    | Jonathan       |
| Change state based on switch press                    | Normal    | David          |
| Take input from 3 ADC sensor channels                 | Normal    | David          |
| Change the speed of each motor through FSM            | Normal    | Jonathan       |
| Go through the different FSM states for motor control | Normal    | David          |
| Go through each speed state                           | Normal    | Jonathan       |
| Configured improper initialization                    | Edge      | Jonathan       |
| Show different movement states of the motors          | Normal    | David          |
| Switch case statement for different mode states       | Normal    | David          |
| Change state based on initial_state value             | Normal    | David          |
| Default to STOP_MOTOR LED state                       | Edge      | Jonathan       |
| No readings on Sharp IR sensor                        | Edge      | David          |
| FSM doesn't go through each speed                     | Edge      | Jonathan       |
| FSM doesn't go through each movement                  | Edge      | David          |
| Default to Stop_Both_Wheels() state                   | Edge      | Jonathan       |

---

# 6. System Integration & Validation

## 6.1 Integration Order & Rationale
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
## 6.2 System-Level Test Matrix
| Requirement                                                                | System Test Method | Evidence                                    | Pass/Fail |
|----------------------------------------------------------------------------|--------------------|---------------------------------------------|-----------|
| System should go through different speed states depending on ADC input     | PWM Speed Test     | `/evidence/Step3_ModuleTests/MOD-TC-009.md` | PASS      |
| System should take input for 3 channels and change state depending on mode  | Mode Control Test  | `/evidence/Step3_ModuleTests/MOD-TC-011.md` | PASS      |
| System should change LED color based off of the current state in each mode | LED FSM Test       | `/evidence/Step3_ModuleTests/MOD-TC-003.md` | PASS      |
## 6.3 Team Assignment
| Task                       | Integration Type                                | Responsibility |
| -------------------------- | ----------------------------------------------- | -------------- |
| Robustness Test            | System - Test for robustness by fault injection | David          |
| Integrate GPIO             | System - driver                                 | Jonathan       |
| Integrate Timers           | System - driver                                 | David          |
| Integrate UART             | System - driver                                 | Jonathan       |
| Integrate PWM              | System - driver                                 | David          |
| Integrate ADC              | System - driver                                 | David          |
| Integrate QEI              | System - driver                                 | David          |
| Integrate Motor Controller | System - module                                 | Jonathan       |
| Integrate IR sensor module | System - module                                 | Jonathan       |
---

# 7. Claim–Evidence–Reasoning (CER)
| Claim                                                  | Evidence                                                                                                                                                                                                  | Reasoning                                                                                               |
|--------------------------------------------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|---------------------------------------------------------------------------------------------------------|
| System meets response time requirements                | [UART Test](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step3-module-testing/evidence/Step3_ModuleTests/MOD-TC-001.md)                        | The UART print to terminal shows successful initialization of PLL to 40Mhz.                             |
| ADC takes 3 channel input from 3 sharp IR sensors      | [3 Channel Sharp IR Visualization](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step3-module-testing/evidence/Step3_ModuleTests/MOD-TC-004.md) | This plot updates with the 3 channel ADC input.                                                         |
| Able to change the on-board LED based on current state | [LED FSM Test](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step3-module-testing/evidence/Step3_ModuleTests/MOD-TC-003.md)                     | This test shows a change in state, based on switch input, that changes the color of the LED.            |
| Able to change direction based on ADC input            | [Mode Control Test](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step3-module-testing/evidence/Step3_ModuleTests/MOD-TC-011.md)                | We need the robot to change FSM states based on the 3-channel input from the ADC, this test shows this. |
### AI Rejected Suggestion
One instance of AI was for ADC debugging and comparison, which was done by David for Step 4, test method and integration of ADC. The issue we encountered as that our ADC1 wasn't working, but when we tried ADC0 from ADC3Sample zip it worked. However, we rejected the AI's proposed solution as we were able to fix the ADC1 ourselves. 

---

# 8. Demonstration Summary
The demonstration video shows the different working modes of the following robot. You first start in an inactive state where the LED is RED meaning that the following robot is inactive. To activate the robot you press the PF4 switch, and the system will default to the Object Following state. In this state, the robot should follow a wall with a distance of 20cm, meaning that if the wall is also approaching the robot, the robot will move backward to maintain distance. If the robot is closer than 20cm to the wall, it will emergency stop. The robustness condition that we tested was when one or more of the sharp IR sensors read a constant 0. This test was done via fault injection as we pulled the right sharp IR sensor at a constant value of 0, then simulated INACTIVE Mode to demonstrate what the logic would look like assuming one of the IR sensors became faulty. This being our only test is because we were not able to implement the entire system to test other potential issues, such as dynamic sensor reading errors (i.e: losing the wall during wall follower mode). For the object follower mode, we observed that our robot was able to follow the robot very accurately. It was also very sensitive to the wall moving in either the left or right directions. For the wall follower mode our robot maintained a good distance away from the wall, and was able to correct itself once it veered closed to the wall. This was good behavior from our system. 

- Object Follower Demonstration Video Link: [Object Follower Mode](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step5-final-demo/evidence/Step5_Final_Demo/DEMO_Object_Follower_Mode.md)
- wall Follower Demonstration Video Link: [Wall Follower Mode](https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-2-a-following-robot-cecs347-team-11/blob/step5-final-demo/evidence/Step5_Final_Demo/DEMO_Wall_Follower_Mode.md)
---

# 9. Conclusion

Through this project we were able to build two different modes for the follower robot which were object and wall-following respectively. In the object follower mode our following robot maintains a distance of 20cm and is also able to turn in the direction the wall is moving. Our wall-following robot follows a wall in both the left and right directions, while also maintaining a 20cm distance from the wall. One of the major challenges that we had encountered was the logic behind the wall-following robot. It took a lot of trial and error to figure out why our robot was not turning how we expected it. For us, it involved a lot of changing of the constants that would affect the turning speed of our robot since it kept crashing into the wall. Eventually we did figure out a number that worked with our robot which was 0.15 and 0.25. We learnt a lot about embedded system design, more specifically, the workflow that comes with it. This Embedded workflow is a transferrable skill that will help us when applying these concepts to industry-level code.

---

# 10. References

List AI log, datasheets, textbooks, technical documentation, and online sources in a consistent citation format.
#### TM4C123
- [TM4C Datasheet](https://www.ti.com/lit/ds/symlink/tm4c123gh6pm.pdf)
- [University of Texas - TM4C123 I/O Registers: See ADC Programming for ADC Timer Trigger Mode](https://users.ece.utexas.edu/~valvano/EE445L/ebook/TM4C123.htm#T_2)
#### Quadrature Encoder Interface 
- [Using the Quadrature Encoder Interface on the Tiva C Launchpad](https://ioprog.com/2023/06/28/using-the-quadrature-encoder-interface-on-the-tiva-c-launchpad/)
- [Quadrature Encoder Interface (QEI) with Rotary Encoder](https://encs4110.me/examples/qei-encoder)
- [YouTube - Understanding & Using Quadrature Encoders](https://youtu.be/o1Oev-B7ScM?si=WrVJiA5tw7A_aALN)
#### PID Controller
- [PID without PhD](https://web2.qatar.cmu.edu/~gdicaro/16311-Fall17/slides/PID-without-PhD.pdf)
- [PID Controller in C: How to Implement](https://simonebertonilab.com/pid-controller-in-c/)
#### C Syntax
- [GNU Manual - Structures](https://www.gnu.org/software/c-intro-and-ref/manual/html_node/Structures.html)
- [GeeksforGeeks - C Structures](https://www.geeksforgeeks.org/c/structures-c/)
- [DEV - Compound Literals in C](https://dev.to/pauljlucas/compound-literals-in-c-5d5)
- [cppreference - struct & union initialization](https://en.cppreference.com/w/c/language/struct_initialization.html)
- [cppreference (C99) - Compound Literals](https://en.cppreference.com/w/c/language/compound_literal.html)
- [innercomputing - Designated Initializers](https://www.innercomputing.com/blog/designated-initializers-and-compound-literals-in-c)