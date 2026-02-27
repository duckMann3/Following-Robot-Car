# Step 2 – System Design & Module Planning

## Step 2 - Assignment Details
1. Develop two distinct design alternatives.
2. Include hardware plan & software implementation for each.
3. Compare designs & select one.
4. Complete Module Design & Assignment Table.

## What to Include in PR
* Two distinct designs (Solution A & B).
* Hardware design for each: GPIO pins, peripherals, external components.
* Compare designs & select one based on trade-offs & constraints.
* Complete Module Design & Assignment Table.

## Modules
*These are the names of the functions/modules that we think we will need in Project 2 design*
- `ModuleTest.c`
	- `LED_SW_Test(void)` 
	- `UART_Test(void)` 
	- `ADC_Test(void)` 
	- `PWM_Test(void` 
- `gpio.c`
	- `PortE_Init(void)` 
	- `PortD_Init(void)` 
	- `PortF_Init(void)` 
	- `PortF_Interrupt_Init(void)` 
- `clock.c`
	- `PLL_Init(void)` 
- `uart.c`
	- `UART0_Init(void)` 
	- `UART0_OutCRLF(void)` 
	- `UART0_InChar(void)` 
	- `UART0_OutChar(uint8_t data)` 
	- `UART0_OutString(uint8_t* ptr)` 
- `pwm.c`
	- `PWM_M1_Init(void)`
- `adc.c`
	- `ADC1_Init(void)` 
	- `ADC1_Channel_Init(uint8_t channel)` 
	- `ADC1_Sequencer_Init(uint8_t sequencer)` 

## General Hardware Pin Assignments
Our general hardware design is to use ADC1 and Sequencer 2 (SS2), which are associated with the corresponding pins seen above. This is to avoid falling into the Hardware Constraints stated in Step 1 (e.g: you cannot use ADC0 sequencer 2 & 3). Also, part of the general pin assignment are the switches that are used to activate the Romi Chassis, as well as PWM Module 1.
### Sharp IR Sensors
ADC1, Sequencer 2 (SS2): 
- **AIN0:** PE3 (SIS 3)
- **AIN1:** PE2 (SIS 2)
- **AIN2:** PE1 (SIS 0)
### On-Board Components
- ***Switch:***
	- **Switch 1:** PF4
	- **Switch 2:** PF0
- ***LEDs:***
	- Green: PF3
	- Blue: PF2
	- Red: PF1
### Romi-Chassis
- ***Power Board:***
	- PWM Pin: PWM Module 1
		- PWM Left: PD0 (Generator 0)
		- PWM Right: PD1 (Generator 1)
	- Direction Pin:
		- DIR Left: PC0
		- DIR Right: PC1

## Design Option A

### Hardware Plan:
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

### Software Feature Implementation Method - Finite State Machine / Control Loops
 FSM states: Inactive (RED), Object Follower (BLUE), Wall Follower (GREEN)
- Control update happens at each ADC completion ISR:
	1. read 3-sample FIFO from SS2
	2. Compute error terms (Mode 1 or Mode 2)
	3. Compute control outputs
	4. Update duty cycles for PD0/PD1 and direction pins (adjust for desired movement)

## Design Option B

### Hardware Plan

### Software Feature Implementation Method

## Selected Design

## Module Design & Assignment Table

| Module Name | Responsibility | Assigned Team Member |
|-------------|---------------|----------------------|
|             |               |                      |
|             |               |                      |
|             |               |                      |
|             |               |                      |
