// PD_Controller.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#ifndef PD_CONTROLLER_H
#define PD_CONTROLLER_H
#include <stdint.h>
#include <stdbool.h>

typedef double real_t;

typedef struct {
  uint32_t setpoint;
  int32_t error;
  real_t Kp;
  real_t Kd;
  real_t prev_error;
} pd_controller_t;

typedef struct {
 uint32_t setpoint;
  int32_t error;
  real_t Kp;
} p_controller_t;

uint32_t update_p_controller(p_controller_t* controller, uint32_t measurement);

// uint32_t Update_PD(pd_controller_t* controller, uint32_t measurement);
int32_t Update_PD(pd_controller_t* controller, uint32_t measurement);

#endif