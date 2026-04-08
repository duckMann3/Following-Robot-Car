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

// #define WALL_TEST_1
// #define WALL_TEST_2
// #define WALL_TEST_3
// #define WALL_TEST_4
#define WALL_TEST_5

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
  // Left/Right Wall Follow:
  WALL_SIDE_MIN = 1500,
  WALL_SIDE_MAX = 4250,
  // Motor Base Speed (Small Values Are For Testing):
  // Motor Base Speed for Sharp Turns:

  //============ Speed Test #1 @ 2000 Base Speed: =============
  #if defined(WALL_TEST_1)
    // NOTE: This turn was somewhat effective (not perfectly 90-degrees
    // but it didn't turn over 90-degrees which is good!!)
    // Center (Find or Hit Wall):
    WALL_FOUND_MAX = 2900,
    BASE_SPEED = 2000,
    BASE_LOW   = 1500,
    BASE_SHARP = 1800,
    TICKS = 8,
  #endif
  //============ Speed Test #2 @ 4000 Base Speed: =============
  #if defined(WALL_TEST_2)
    // Center (Find or Hit Wall):
    WALL_FOUND_MAX = 2200,
    BASE_SPEED = 4000,
    BASE_LOW   = 800,
    BASE_SHARP = 3000,
    TICKS = 4,
  #endif
  //============ Speed Test #3 @ 6000 Base Speed: =============
  #if defined(WALL_TEST_3)
    // Center (Find or Hit Wall):
    WALL_FOUND_MAX = 1500,
    BASE_SPEED = 6000,
    BASE_LOW   = 800,
    BASE_SHARP = 4000,
    TICKS = 3,
  #endif
  //============ Speed Test #4 @ 8000 Base Speed: =============
  #if defined(WALL_TEST_4)
    // Center (Find or Hit Wall):
    WALL_FOUND_MAX = 1500,
    BASE_SPEED = 8698, // 7200
    BASE_LOW   = 2000,
    BASE_SHARP = 4100,
    TICKS = 2
  #endif
  //============ Speed Test #5 @ 7500 Base Speed: =============
  #if defined(WALL_TEST_5)
    // Center (Find or Hit Wall):
    WALL_FOUND_MAX = 1500,
    BASE_SPEED = 8700, 
    BASE_LOW   = 3200, // 2000 
    BASE_SHARP = 5100,
    TICKS = 3
  #endif
};

Wall_Follower_States_t Wall_Followe_Read_Events(adc_readings_t adc_values, Wall_Flag_t* Set_Flag);

void Wall_Follower_FSM(Wall_Follower_States_t events, Wall_Flag_t Set_Flag, MotorController_t* motor, pd_controller_t* pd, adc_readings_t adc_values);

#endif