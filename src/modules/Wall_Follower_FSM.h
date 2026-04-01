// Wall_Follower_FSM.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#ifndef WALL_FOLLOWER_FSM_H
#define WALL_FOLLOWER_FSM_H

#include <stdint.h>
#include "Motor_Controller.h"


enum {
  EMERGYENCY_STOP = 4000,
  WALL_FOUND_MAX = 2100,
  // Wall Follower Thresholds:
  WALL_FOLLOW_SIDE_THRESHOLD_MIN = 1500,
  WALL_FOLLOW_SIDE_THRESHOLD_MAX = 4040,

  BASE_SPEED = 5000
};

/*
void Detect_Object_State(FOLLOWER_STATES* follower_state, adc_readings_t adc_values, ObjectState_t* object_state, uint32_t* ticks);

bool ADC_Read_Min(adc_readings_t* readings, Detect_Thresholds_t eval);

bool ADC_Read_Detect(adc_readings_t* readings);

typedef enum { LEFT_WALL, RIGHT_WALL, NONE } follower_flag_t;
typedef enum { NO_WALL_FOUND, WALL_FOUND, TURN, U_TURN } follower_states_t;

typedef struct {
  // MotorController_t state = {IDLE, {STOP, STOP}};
  follower_flag_t wall_state;
  follower_states_t fsm_state;
} Wall_Follower_t;

void update_fsm(int event);

*/
#endif