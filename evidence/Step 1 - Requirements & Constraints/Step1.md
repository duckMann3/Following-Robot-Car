1. Create a checklist of functional requirements (RQ-##).
2. Identify design and hardware constraints (CN-##).
3. Ensure requirements are clear, measurable, and testable.
# Checklist of Functional Requirements
- [ ] Robot starts in Mode 1
- [ ] LED intialized to RED
- [ ] motors start off
## Mode 1
- [ ] Maintain a fixed distance of 20 cm from an object in front.
  - [ ] Move forward when object moves forward
  - [ ] Move backward when object moves backwward
  - [ ] Turn when the object turns
    - [ ] left
    - [ ] right
    - [ ] forward
    - [ ] backward
  - [ ] stop when the object stops
  - [ ] Stop when object is out of range
  - [ ] LED set to BLUE
## Mode 2 (Wall Follower)
- [ ] Follow a wall while maintaining a safe distance
- [ ] Determine if the wall is closer on left/right
- [ ] Maintain safe distance
- [ ] Don't touch any wall or obstacle
- [ ] LED set to GREEN
# Hardware Constraints
* PLL is made to set System Clock higher than 16 MHz
* Hardware PWM used for motor control
* Use one or more ADC sample sequencer(s) for three analog inputs from Sharp IR
sensors
* Use three sharp IR sensors
* Six AAA batteries

# AI Usage Log
| AI Log | Binh | Matthew | Monzer |
| ------ | ---- | ----- | ------- | ------ |
| Did you use AI?                     | No | No | No |
| What AI Tool?                       | N/A | N/A | N/A |
| What prompt(s) did you use?         | N/A | N/A | N/A | 
| What was the output?                | N/A | N/A | N/A |
| Did you accept the AI's suggestion? | N/A | N/A | N/A |
| Why, or why not?                    | N/A | N/A | N/A |
