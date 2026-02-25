# Robot Control System

## Step 1 – Requirements & Constraints

---

## 1. Requirements

### General Requirements
- The robot shall start in an inactive state.
- **Mode 1 - Object Follower:** The robot shall maintain approximately 20 cm distance from an object in front. The robot will move in relation to the object in front of it. It must also stop and turn on RED LED if object is less than 10 cm in front.
- **Mode 2 - Wall Follower:** The robot shall detect whether a wall is closer on the left or the right.
- **Hardware Requirements:** The system must use hardware PWM for motor control & ADC in sharp IR sensor configuration for distance sensing.

### Checklist
*<br>Initialization & General Requirements</br>*
* [ ] RQ-01: Battery pack with 6 AA batteries.
- [ ] RQ-02: Interface 3 IR Sensors
- [ ] RQ-03: Initialize PWM
- [ ] RQ-04: Initialize ADC 
- [ ] RQ-05: INITIAL STATE Robot starts in INACTIVE STATE (LED RED) & MOTORS OFF.
*<br>Switch Functions</br>*
- [ ] RQ-06: Switch 1 (PF4): Toggle Activate / Deactivate
- [ ] RQ-07: Switch 2 (PF0): Toggle Mode (only when active)
- [ ] RQ-08: Pressing Switch 2 while inactive has NO EFFECT
- [ ] RQ-09: When activated, or when switching modes, the robot performs **10 consecutive sensor readings** before executing behavior.
*<br>Mode 1 - Object Follower</br>*
- [ ] RQ-10: Maintain a fixed distane of 20 cm from object in front.
- [ ] RQ-11: Move forward if object moves forward.
- [ ] RQ-12: Move backward if object moves backward.
- [ ] RQ-13: Turn left if object turns left, including forward & backwards.
- [ ] RQ-14: Turn right if object turns right, including forward & backward.
- [ ] RQ-15: Stop if object stops.
- [ ] RQ-16: Stop if object is out of range.
- [ ] RQ-17: Emergency Stop Condition: If an object is placed closer than 10 cm in front, the robot stops and transitions to INACTIVE STATE (LED RED).
*<br>Mode 2 - Wall Follower</br>*
- [ ] RQ-18: Follow a wall while maintaining a safe distance (10 cm). 
- [ ] RQ-19: Detect whether a wall is closer on the left or right. 
- [ ] RQ-20: Follow one wall (right wall). 
- [ ] RQ-21: Does not touch any wall or obstacle. 
- [ ] RQ-22: If an object is placed closer than 10 cm, the robot stops and transitions to INACTIVE STATE.

---

## 2. Constraints

### Hardware Constraints
- [ ] CN-01: **ADC0 Sample Sequencers 2 and 3** may **NOT** be used.  

### Timing Constraints
- [ ] CN-02: The system clock must operate between **16 MHz and 80 MHz**.  

### Safety Constraints  
- [ ] CN-03: The robot must **stop immediately** if an object is closer than **10 cm**.  
- [ ] CN-04: Disconnect external power supply from Launchpas VBUS pin when debugging or downloading code.  
- [ ] CN-05: Maintain a safe distance from the wall (10cm).  

---

## AI Verification Summary
- No AI used for this step.