# Robot Control System

## Step 1 – Requirements & Constraints

---

## 1. Requirements

### General Requirements
- The robot shall start in an inactive state.
- **Mode 1 - Object Follower:** The robot shall maintain approximately 20 cm distance from an object in front. The robot will move in relation to the object in front of it. It must also stop and turn on RED LED if object is less than 10 cm in front.
- **Mode 2 - Wall Follower:** The robot shall detect whether a wall is closer on the left or the right.
- **Hardware Requirements:** The system must use hardware PWM for motor control & ADC in sharp IR sensor configuration for distance sensing.
#### Checklist:
*Initialization & General Requirements*
- [ ] RQ-0: Battery pack with 6 AA batteries.
- [ ] RQ-0: Interface 3 IR Sensors
- [ ] RQ-0: Initialize PWM
- [ ] RQ-0: Initialize ADC 
- [ ] RQ-0: INITIAL STATE Robot starts in INACTIVE STATE (LED RED) & MOTORS OFF.
* Switch Functions:
- [ ] RQ-0: Switch 1 (PF4): Toggle Activate / Deactivate
- [ ] RQ-0: Switch 2 (PF0): Toggle Mode (only when active)
- [ ] RQ-0: Pressing Switch 2 while inactive has NO EFFECT
- [ ] RQ-0: When activated, or when switching modes, the robot performs **10 consecutive sensor readings** before executing behavior.
*Mode 1 - Object Follower*
- [ ] RQ-0: Maintain a fixed distane of 20 cm from object in front.
- [ ] RQ-0: Move forward if object moves forward.
- [ ] RQ-0: Move backward if object moves backward.
- [ ] RQ-0: Turn left if object turns left, including forward & backwards.
- [ ] RQ-0: Turn right if object turns right, including forward & backward.
- [ ] RQ-0: Stop if object stops.
- [ ] RQ-0: Stop if object is out of range.
- [ ] RQ-0: Emergency Stop Condition: If an object is placed closer than 10 cm in front, the robot stops and transitions to inactive state (LED RED).
*Mode 2 - Wall Follower*
- [ ] RQ-0: 
- [ ] RQ-0: 
- [ ] RQ-0: 
- [ ] RQ-0: 
---

## 2. Constraints

### Hardware Constraints
- **ADC0 Sample Sequencers 2 and 3** may **NOT** be used.

### Timing Constraints
- The system clock must operate between **16 MHz and 80 MHz**.

### Safety Constraints
- The robot must **stop immediately** if an object is closer than **10 cm**.

---

## AI Verification Summary
- Verification Summary if used to validate requirements listed or put No AI used
