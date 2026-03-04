#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <stdint.h>

typedef enum {
    STATE_IDLE,
    STATE_FORWARD,
    STATE_BACKWARD,
    STATE_LEFT,
    STATE_RIGHT,
    STATE_PIVOT_LEFT,
    STATE_PIVOT_RIGHT
} TEST_MOTOR_STATES;

typedef struct {
    TEST_MOTOR_STATES state;
    uint16_t speed; // Duty cycle for PWM
} MotorController_t;

#define SPEED 0

MotorController_t Basic_Movements = {STATE_IDLE, SPEED};


#endif