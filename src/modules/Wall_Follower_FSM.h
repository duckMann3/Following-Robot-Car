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
#include "IR_Sensor.h"
#include "LED_FSM.h"
#include "Motor_Controller.h"
#include "PD_Controller.h"

typedef enum { LEFT_WALL, RIGHT_WALL, NOT_SET } Wall_Flag_t;

typedef enum { NO_WALL_FOUND, WALL_FOUND, TURN, U_TURN } Wall_Follower_States_t;

//=====================================
//       WALL FOLLOWER THRESHOLDS
//=====================================
enum {
  // Center (Find or Hit Wall):
  // WALL_FOUND_MAX = 2900,
  WALL_FOUND_MAX = 2500,
  // Left/Right Wall Follow:
  WALL_SIDE_MIN = 1500,
  WALL_SIDE_MAX = 4250,
  // Motor Base Speed (Small Values Are For Testing):
  // Motor Base Speed for Sharp Turns:
  BASE_LOW   = 2000,
  BASE_SHARP = 4000,
  //============ Speed Test #1 @ 2000 Base Speed: =============
  /* 
      NOTE: This turn was somewhat effective (not perfectly 90-degrees
      but it didn't turn over 90-degrees which is good!!)
  */
  BASE_SPEED_TEST_1 = 2000,
  TEST_1_BASE_LOW   = 1500,
  TEST_1_BASE_SHARP = 1800,
  TICKS_TEST_1 = 8,
  //============ Speed Test #2 @ 4000 Base Speed: =============
  BASE_SPEED_TEST_2 = 4000,
  TEST_2_BASE_LOW   = 500,
  TEST_2_BASE_SHARP = 3000,
  TICKS_TEST_2 = 4,
};

Wall_Follower_States_t Wall_Followe_Read_Events(adc_readings_t adc_values, Wall_Flag_t* Set_Flag);

void Wall_Follower_FSM(Wall_Follower_States_t events, Wall_Flag_t Set_Flag, MotorController_t* motor, pd_controller_t* pd, adc_readings_t adc_values);

#endif