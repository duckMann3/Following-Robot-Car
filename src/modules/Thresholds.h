// Thresholds.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#ifndef THRESHOLDS_H
#define THRESHOLDS_H

#include <stdint.h>
#include <stdbool.h>
#include "../drivers/adc.h"
#include "LED_FSM.h"
#include "Motor_Controller.h"

typedef enum {
  OBJECT_IN_RANGE,
  OBJECT_OUT_OF_RANGE
} ObjectState_t;

typedef enum {
  EMERGYENCY_STOP_10CM_MAX = 4000,
  SET_POINT_THRESHOLD_MIN = 1615,
  SET_POINT_THRESHOLD_MAX = 1665,

  DETECT_ON_THRESHOLD_MIN = 1600,
  DETECT_ON_THRESHOLD_MAX = 2500,

  DETECT_ON_SIDE_MIN = 3000,
  DETECT_ON_SIDE_MAX = 3000,

  DETECT_ON_TICK_COUNT = 10,
  DETECT_EMERGENCY_TICK_COUNT = 5,
  DETECT_OFF_TICK_COUNT = 12,

  ERR_NORM = -1
} Detect_Thresholds_t;

enum {
  EMERGYENCY_STOP = 4000,
  WALL_FOUND_MAX = 2100,
  // Wall Follower Thresholds:
  WALL_FOLLOW_SIDE_THRESHOLD_MIN = 1500,
  WALL_FOLLOW_SIDE_THRESHOLD_MAX = 4040,

  BASE_SPEED = 5000
};

void Detect_Object_State(FOLLOWER_STATES* follower_state, adc_readings_t adc_values, ObjectState_t* object_state, uint32_t* ticks);

bool ADC_Read_Min(adc_readings_t* readings, Detect_Thresholds_t eval);

bool ADC_Read_Detect(adc_readings_t* readings);

#endif // WALL_FOLLOWER_THRESHOLDS_H