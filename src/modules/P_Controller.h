// PID_Controller.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#ifndef P_CONTROLLER_H
#define P_CONTROLLER_H
#include <stdint.h>
#include <stdbool.h>
#include "../drivers/adc.h"
#include "LED_FSM.h"
#include "Motor_Controller.h"

typedef double real_t;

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
typedef enum {
  OBJECT_IN_RANGE,
  OBJECT_OUT_OF_RANGE
} ObjectState_t;

typedef enum {
  EMERGYENCY_STOP_10CM_MAX =  3800,
  // Thresholds for Object Detection (Approx. 10 cm):
  DETECT_ON_THRESHOLD_MIN  =  1580,
  DETECT_ON_THRESHOLD_MAX  =  2500,
  // Left & Right Detection Thresholds:
  DETECT_ON_SIDE_MIN       =  1650,
  DETECT_ON_SIDE_MAX       =  3000,
  // Left & Right Detection Thresholds:
  DETECT_ON_LEFT_MAX       =  2500,
  DETECT_ON_RIGHT_MAX      =  2500,
  // Setpoint & Error Manipulation:
  SET_POINT_MODE_1         =  2000,
  NORM_ERR                 = -1,
  // Tick:
  DETECT_ON_TICK           =  5,
  DETECT_EMRGENCY_TICK     =  3,
  DETECT_OFF_TICK          =  7
} Detect_Thresholds_t;

// =======================================================
//      WALL FOLLOWER: KEEP TRACK OF WALL IN RANGE
// =======================================================
typedef enum {
  LEFT_WALL,
  RIGHT_WALL,
  NONE
} Wall_Follower_State_t;

enum {
  // Setpoint values for Wall Follower:
  SET_POINT_MODE_2               = 3150,
  SET_POINT_CENTER               = 800,
  // Object Lost Thresholding:
  WALL_FOUND_MAX                 = 2000,
  // Wall Follower Thresholds:
  WALL_FOLLOW_SIDE_THRESHOLD_MIN = 2300,
  WALL_FOLLOW_SIDE_THRESHOLD_MAX = 4040,
  // Wall Follower Base Motor Speed:
  BASE_SPEED                     = 2000,
  BASE_SPEED_FAST                = 4000,
  TURN_TICKs                     = 2
};

void Detect_Object_State(FOLLOWER_STATES* follower_state, adc_readings_t adc_values, ObjectState_t* object_state, uint32_t* ticks);

bool ADC_Read_Min(adc_readings_t* readings, Detect_Thresholds_t eval);

bool ADC_Read_Max(adc_readings_t* readings, Detect_Thresholds_t eval);

bool ADC_Read_Detect(adc_readings_t* readings);

bool ADC_Center(adc_readings_t* readings, Detect_Thresholds_t min_eval, Detect_Thresholds_t max_eval);

#endif