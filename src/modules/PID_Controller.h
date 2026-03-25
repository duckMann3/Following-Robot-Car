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

<<<<<<< HEAD:src/modules/P_Controller.h
=======
// typedef struct {
//   real_t Kp, Ki, Kd;
//   real_t Ts;
//   real_t integrator;
//   real_t prev_measurement;
// 
//   real_t out_min, out_max;
//   real_t int_min, int_max;
// } PID_Controller_t;

typedef struct {
  real_t Kp;
  direction_t direction;
  uint32_t setpoint;
  uint32_t measurement;
  int32_t error;
} P_Controller_t;

// =======================================================
//    OBJECT FOLLOWER: KEEP TRACK OF OBJECT IN RANGE
// =======================================================
>>>>>>> parent of 189ccb8 (Changes to code for demo):src/modules/PID_Controller.h
typedef enum {
  OBJECT_IN_RANGE,
  OBJECT_OUT_OF_RANGE
} ObjectState_t;

typedef enum {
  // Thresholds for Object Detection (20 cm):
  SET_POINT_THRESHOLD_MIN  =  1615,
  SET_POINT_THRESHOLD_MAX  =  1665,
  DETECT_ON_THRESHOLD_MIN  =  1600,
  DETECT_ON_THRESHOLD_MAX  =  2500,
  DETECT_ON_TICK_COUNT     =  10,
  DETECT_OFF_TICK_COUNT    =  20
} Detect_Thresholds_t;

// =======================================================
//      WALL FOLLOWER: KEEP TRACK OF WALL IN RANGE
// =======================================================
// Left/Right Wall Flag:
typedef enum {
  LEFT_WALL,
  RIGHT_WALL,
  NONE
} Wall_Follower_State_t;

enum {
  // Object Lost Thresholding:
  EMERGYENCY_STOP_10CM_MAX       = 4000,
  WALL_FOUND_MAX                 = 2200,
  // Wall Follower Thresholds:
  WALL_FOLLOW_SIDE_THRESHOLD_MIN = 2300,
  WALL_FOLLOW_SIDE_THRESHOLD_MAX = 4040
};

// real_t PID_Controller_Update(PID_Controller_t* pid, real_t setpoint, real_t measurement);

uint32_t PID_Controller_Update(P_Controller_t* pid, adc_readings_t adc_values, adc_readings_t error);

void Detect_Object_State(FOLLOWER_STATES* follower_state, adc_readings_t adc_values, ObjectState_t* object_state, uint32_t* ticks);

bool ADC_Read_Min(adc_readings_t* readings, Detect_Thresholds_t eval);

bool ADC_Read_Max(adc_readings_t* readings, Detect_Thresholds_t eval);

#endif