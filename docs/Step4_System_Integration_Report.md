# Step 4 – System Integration & Verification

## What You Must Do:
- [ ] Implement all required features & integrate features in `main.c`
- [X] Document integration order & reasoning
- [ ] Create Final Call Graph
= [ ] Create a Final Data Flow Diagram
- [ ] Perform at least one robust test
- [ ] Write 3-5 CER (Claim-Evidence-Reasoning) entries
- [ ] Store evidence in `evidence/Step4_Robustness/`
## Integration Order
1. `drivers/`: GPIO, Timers, & UART
	- **GPIO:** The first peripheral that we integrated was GPIO, specifically PortF for the on-board switches (PF4 & PF0) & LEDs (PF3-1). We also initialized the interrupts for the switches here too in single, falling edge trigger mode. We chose to set up GPIOs first because it was the easiest to implement then test immediately.
    	- **Timers:** Next, setting up the system clock and timers were the easiest, such as PLL and any busy wait or variable delays used for simple timing checks. This was implemented next, because we wanted to write tests next using UART.
	- **UART:** Finally, for the first part of driver initialization, we wrote UART. The purpose of this was to print out the ADC values in order to check them progressively, instead of using a hardware debugger or logic analyzer. Using such tools can be inaccurate or tedious to set up and troubleshoot. UART became our final test to check if both PLL and the switches were working properly using visual, serial output. 
2. `drivers`/: ADC & PWM
	- **PWM:** After finishing the initial drivers, we moved on to PWM. We chose this to implement first because it was the next easiest peripheral to implemented following the lectures in class. In the corresponding PWM files, we used Module 1, Generators 0 and 1. Also, we wrote the basic commands for stopping, starting, and turning left/right for the Romi Chassis. These functions are in the drivers folder because they modify registers, which aligns with design details recommended in the lecture on embedded systems design that features design patterns like encapsulation and OOP principles.

## Final Call Graph

## Final Data Flow Diagram

## System-Level Traceability Table

| Requirement | System Test Method | Evidence | Pass/Fail |
|-------------|-------------------|----------|-----------|

## CER Lite

## Robustness Test Description

## AI Verification Summary
