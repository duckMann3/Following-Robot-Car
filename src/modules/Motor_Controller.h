// Motor_Controller.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes


#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <stdint.h>

// ===========================================
//              MOTOR TESTING CODE
// ===========================================
/* Control Logic for Power Board:
 * PB3-0
 * Left:  PB3 (SLP'), PB2 (DIR)
 * Right: PB1 (SLP'), PB0 (DIR)
 *       LEFT        RIGHT
 *   (SLP')(DIR) (SLP') (DIR)
 */
typedef enum {
    FORWARD  = 0x0F, // 1111
    BACKWARD = 0x0A, // 1010
    LEFT     = 0x0B, // 1011
    RIGHT    = 0x0E  // 1110
} direction_t;

typedef enum {
    STOP = 0,
    SPEED_35   = 3500,
    SPEED_60   = 6000,
    SPEED_80   = 8000,
    SPEED_98   = 9800
} speed_t;

typedef struct {
    direction_t state;
    speed_t speed[2]; // Duty cycle for PWM
    // void (*run)(const MotorController_t*); // Function pointer to run the motor based on state and speed
} MotorController_t;

#define DIRECTION               (*((volatile uint32_t *)0x4000503C))
#define GPIO_PORTB_PIN_EN       0x0000000F // Mask for Direction Control
#define GPIO_PORTB_PCTL_VALUE   0x0000FFFF

void PortB_Direction_Init(void);

void Romi_Chassis_Test_1(void);

void Wall_Finder_With_Toggle(uint32_t ir_value);

void Run_State_Machine(const MotorController_t* motor_controller);

#endif