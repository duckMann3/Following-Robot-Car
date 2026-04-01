// Object_Follower_FSM.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#ifndef OBJECT_FOLLOWER_FSM_H
#define OBJECT_FOLLOWER_FSM_H

#include "../drivers/adc.h"
#include "LED_FSM.h"
#include "Motor_Controller.h"
#include "PD_Controller.h"
#include <stdint.h>

//=======================================
//          OBJECT FOLLOWR STATES
//=======================================
typedef enum {
    NO_OBJECT_DETECTED,
    FORWARD_BACK,
    TURN_FACE_LEFT,
    TURN_FACE_RIGHT,
    FORWARD_BACK_PIVOT_LEFT,
    FORWARD_BACK_PIVOT_RIGHT,
    EMERGENCY_STOP
} Obj_Follower_State_t;

//=====================================
//       OBJECT FOLLOWER THRESHOLDS
//=====================================
typedef enum {
  EMERGYENCY_STOP_10CM_MAX = 3800, // Max stop
  // Center Sensor Threshold:
  DETECT_ON_MIN = 1500, 
  DETECT_ON_MAX = 3200, 
  // Left & Right Sensor Threshold:
  DETECT_ON_SIDE_MIN = 1500,
  DETECT_ON_SIDE_MAX = 3200,
  // Normalize negative errors:
  ERR_NORM = -1
} Detect_Thresholds_t;

Obj_Follower_State_t Obj_Follower_Read_Events(adc_readings_t adc_values); 
void Object_Follower_FSM(FOLLOWER_STATES* State, Obj_Follower_State_t events, MotorController_t* motor, p_controller_t* p, adc_readings_t adc_values);

#endif // OBJECT_FOLLOWER_FSM_H