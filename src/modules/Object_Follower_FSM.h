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
  OBJECT_IN_RANGE,
  OBJECT_OUT_OF_RANGE
} ObjectState_t;

typedef enum {
  EMERGYENCY_STOP_10CM_MAX = 3800,
  SET_POINT_THRESHOLD_MIN = 1615,
  SET_POINT_THRESHOLD_MAX = 1665,

  DETECT_ON_MIN = 1500,
  DETECT_ON_MAX = 3200,

  DETECT_ON_SIDE_MIN = 1500,
  DETECT_ON_SIDE_MAX = 3200,

  DETECT_ON_TICK_COUNT = 10,
  DETECT_EMERGENCY_TICK_COUNT = 5,
  DETECT_OFF_TICK_COUNT = 12,

  ERR_NORM = -1
} Detect_Thresholds_t;

Obj_Follower_State_t ADC_Read_Events(adc_readings_t adc_values);
void Object_Follower_FSM(FOLLOWER_STATES* State, Obj_Follower_State_t events, MotorController_t* motor, p_controller_t* p, adc_readings_t adc_values);

#endif // OBJECT_FOLLOWER_FSM_H