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
#include <stdbool.h>
#include "../drivers/adc.h"
#include "LED_FSM.h"
#include "Motor_Controller.h"

typedef double real_t;

typedef struct {
  real_t Kp, Ki, Kd;
  real_t Ts;
  real_t integrator;
  real_t prev_measurement;

  real_t out_min, out_max;
  real_t int_min, int_max;
} PID_Controller_t;

// typedef struct {
//   real_t derState;           // Last position input
//   real_t integrateState;     // Integrator state
//   real_t integrateMx,        // Max & Min allowed integrator state
//           integrateMin,
//           integrateGain;
//   real_t Kp,                 // Proportional gain
//           Ki,                 // Integral gain
//           Kd;                 // Derivative gain
// } PID_Controller_t;

typedef enum {
  OBJECT_IN_RANGE,
  OBJECT_OUT_OF_RANGE
} ObjectState_t;

typedef enum {
  LEFT_WALL,
  RIGHT_WALL,
  NONE
} Wall_Follower_State_t;

typedef enum {
  // Thresholds for Object Detection (20 cm):
  SET_POINT_THRESHOLD_MIN  =  1615,
  SET_POINT_THRESHOLD_MAX  =  1665,
  DETECT_ON_THRESHOLD_MIN  =  1600,
  DETECT_ON_THRESHOLD_MAX  =  2500,
  DETECT_ON_TICK_COUNT     =  10,
  DETECT_OFF_TICK_COUNT    =  20
} Detect_Thresholds_t;

// ==============================================================
//            OBJECT / WALL FOLLOWER DETECTION THRESHOLDS 
// ==============================================================
// Object Lost Thresholding:
#define EMERGYENCY_STOP_10CM_MAX        4000
#define WALL_FOUND_MAX                  3000
// Wall Follower Thresholds:
#define WALL_FOLLOW_SIDE_THRESHOLD_MIN  3500
#define WALL_FOLLOW_SIDE_THRESHOLD_MAX  4000

#define TS_SEC                          0.01

real_t PID_Controller_Update(PID_Controller_t* pid, real_t setpoint, real_t measurement);

uint32_t ADC_Read_Evaluator(adc_readings_t* readings, Detect_Thresholds_t eval);

void Detect_Object_State(FOLLOWER_STATES* follower_state, adc_readings_t adc_values, ObjectState_t* object_state, uint32_t* ticks);

bool ADC_Read_Min(adc_readings_t* readings, Detect_Thresholds_t eval);

bool ADC_Read_Max(adc_readings_t* readings, Detect_Thresholds_t eval);

/*
if((adc_average > DETECT_ON_THRESHOLD_MIN && adc_average < DETECT_ON_THRESHOLD_MAX) && ticks > 10) {
    object_state = OBJECT_IN_RANGE;
    ticks = 0;
  } else if(adc_average > EMERGYENCY_STOP_10CM_MAX && ticks > 10) {
    ticks = 0;
    object_state = OBJECT_OUT_OF_RANGE;
    State = INACTIVE;
  } else if (ticks > 30) {
    object_state = OBJECT_OUT_OF_RANGE;
    ticks = 0;
  }
}
*/

// real_t pid_output = PID_Controller_Update(&pid, error, adc_values.center);
  /*
  PID_Controller_t pid = {
    .setpoint = setpoint,
    .derState = 0,
    .integrateState = 0,
    .integrateMx = 1000,
    .integrateMin = -1000,
    .Kp = 0.5,
    .Ki = 0.1,
    .Kd = 0.05,
    .motor_driver = {IDLE, {STOP, STOP}}
  };
  */ 

#endif