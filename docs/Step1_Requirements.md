# Robot Control System

## Step 1 – Requirements & Constraints

---

## 1. Requirements

### General Requirements
- The robot shall start in an **inactive state**.

### Mode 1 – Object Follower
- The robot shall maintain approximately **20 cm** distance from an object in front.

### Mode 2 – Wall Follower
- The robot shall detect whether a wall is closer on the **left** or right side.

### Hardware Requirements
- The system shall use **hardware PWM** for motor control.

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
