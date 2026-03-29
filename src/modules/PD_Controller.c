// PD_Controller.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#include "PD_Controller.h"

uint32_t update_pd_controller(pd_controller_t* controller, uint32_t measurement) {
    // Calculate error
    controller -> error = controller -> setpoint - measurement;

    // Calculate derivative
    real_t derivative = controller -> error - controller -> previous_error;

    // Update previous error
    controller -> previous_error = controller -> error;

    // Calculate control output (not used in current implementation, but can be returned or used to adjust motor speeds)
    real_t control_output = (controller -> Kp * controller -> error) + (controller -> Kd * derivative);
    return (uint32_t)control_output;
}