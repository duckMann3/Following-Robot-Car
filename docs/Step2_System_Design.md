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

### Software Feature Implementation Method
FSM or polling(if-else check)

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
