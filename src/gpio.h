// gpio.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

// 
#ifndef GPIO_H
#define  GPIO_H

#include <stdint.h>

// ********* Currently for Testing: Peer Review Needed *********
typedef enum {
    INACTIVE,
    ACTIVE_MODE_1,
    ACTIVE_MODE_2
} FOLLOWER_STATES;

#define SW1_MASK             0x10
#define SW2_MASK             0x01

// Updated Design: PortF Single LED MACRO
#define LED                  (*((volatile uint32_t*)0x40025038)) // PF3-1 (RGB LEDs)

// LED Color Masks
// Standard:
#define OFF   0x00  // STOP
#define RED   0x02  // INACTIVE
#define BLUE  0x04  // ACTIVE MODE 1
#define GREEN 0x08  // ACTIVE MODE 2

// Extra:
#define WHITE  0x0E // Forward
#define PURPLE 0x06 // Backward
#define YELLOW 0x0A // Left Turn
#define CYAN   0x0C // Right Turn

/*  Consider Directions:
    - Forward:     Both motors (DIR = HIGH) (LED Solid)
    - Backward:    Both motors (DIR = LOW)  (LED Blinking)
    FORWARD Turning:
    - Left Turn:   Left Fast, Right Slow (DIR = HIGH)
    - Right Turn:  Left Slow, Right Fast (DIR = HIGH) 
    - Sharp Left:  Left Fast, Right Stop (DIR = HIGH)
    - Sharp Right: Left Stop, Right Fast (DIR = HIGH)
    BACKWARD Turning:
    - Left Turn:   Left Fast, Right Slow (DIR = LOW)
    - Right Turn:  Left Slow, Right Fast (DIR = LOW) 
    - Sharp Left:  Left Fast, Right Stop (DIR = LOW)
    - Sharp Right: Left Stop, Right Fast (DIR = LOW)
 */

// Initial Design: Separate LED MACROS
#define PF1                  (*((volatile uint32_t*)0x40025008))
#define PF2                  (*((volatile uint32_t*)0x40025010))
#define PF3                  (*((volatile uint32_t*)0x40025020))

#define SW1                  (*((volatile uint32_t*)0x40025040))
#define SW2                  (*((volatile uint32_t*)0x40025004))

#define LEFT_DIR_PC4         (*((volatile uint32_t*)0x40006010))
#define RIGHT_DIR_PC5        (*((volatile uint32_t*)0x40006020))

// ********* Currently for Testing: Peer Review Needed *********
#define LEFT                 0x00000010 // 0001_0000 (Mask to turn Sharp Left)
#define RIGHT                0x00000020 // 0010_0000 (Mask to turn Sharp Right)
#define STOP_MOTOR           0x00000030 // 0011_0000 (Mask with Negation to STOP)

void PortF_Init(void);

void Activate_SW_Intrpt(void);

void PortC_Init(void);

#endif
