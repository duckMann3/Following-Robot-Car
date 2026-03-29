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
  EMERGYENCY_STOP_10CM_MAX = 4000,
  SET_POINT_THRESHOLD_MIN = 1615,
  SET_POINT_THRESHOLD_MAX = 1665,

  DETECT_ON_MIN = 1600,
  DETECT_ON_MAX = 2500,

  DETECT_ON_SIDE_MIN = 3000,
  DETECT_ON_SIDE_MAX = 3000,

  DETECT_ON_TICK_COUNT = 10,
  DETECT_EMERGENCY_TICK_COUNT = 5,
  DETECT_OFF_TICK_COUNT = 12,

  ERR_NORM = -1
} Detect_Thresholds_t;

uint32_t ADC_Read_Events(adc_readings_t adc_values);
void Object_Follower_FSM(Obj_Follower_State_t events, MotorController_t* motor, p_controller_t* p, adc_readings_t adc_values);

#endif // OBJECT_FOLLOWER_FSM_H