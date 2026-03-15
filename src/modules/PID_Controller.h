// PID_Controller.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#ifndef PID_CONTROLLER_H
#define PID_CONTROLLER_H
#include <stdint.h>

typedef double real_t;

typedef struct {
    real_t derState;           // Last position input
    real_t integrateState;     // Integrator state
    real_t integrateMx,        // Max & Min allowed integrator state
           integrateMin;
    real_t Kp,                 // Proportional gain
           Ki,                 // Integral gain
           Kd;                 // Derivative gain
} PID_Controller_t;

real_t PID_Controller_Update(PID_Controller_t* pid, real_t error, real_t position);

#endif