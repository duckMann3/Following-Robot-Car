// Wall_Follower_FSM.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#include "Motor_Controller.h"
#include "Wall_Follower_FSM.h"

// bool ADC_Read_Min(adc_readings_t* readings, Detect_Thresholds_t eval) {
//     return (readings -> center > eval ||
//             readings -> right  > eval ||
//             readings -> left   > eval);
// }
// 
// bool ADC_Within_Threshold(uint32_t value, Detect_Thresholds_t min, Detect_Thresholds_t max) {
//     return value > min && value < max;
// }
// 
// bool ADC_Read_Detect(adc_readings_t* readings) {
//     return (readings -> center > DETECT_ON_THRESHOLD_MIN && readings -> center < DETECT_ON_THRESHOLD_MAX) ||
//            (readings -> right  > DETECT_ON_SIDE_MIN && readings -> right  < DETECT_ON_SIDE_MAX) ||
//            (readings -> left   > DETECT_ON_SIDE_MIN && readings -> left   < DETECT_ON_SIDE_MAX);
// }

Wall_Follower_States_t Wall_Followe_Read_Events(adc_readings_t adc_values, Wall_Flag_t* Set_Flag) {
    Wall_Follower_States_t event = NO_WALL_FOUND;
 
    if(adc_values.left > WALL_SIDE_MIN && adc_values.left < WALL_SIDE_MAX) {
        if(*Set_Flag == NOT_SET) {
            *Set_Flag = LEFT_WALL;
        }
        event = WALL_FOUND;
    } else if(adc_values.right > WALL_SIDE_MIN && adc_values.right < WALL_SIDE_MAX) {
        if(*Set_Flag == NOT_SET) {
            *Set_Flag = RIGHT_WALL;
        }
        event = WALL_FOUND;
    } else if (*Set_Flag != NOT_SET) {
        event = U_TURN;
    }

    if(adc_values.center > WALL_FOUND_MAX) {
        event = TURN;
    }

    return event;
}

void Wall_Follower_FSM(Wall_Follower_States_t events, Wall_Flag_t Set_Flag, MotorController_t* motor, pd_controller_t* pd, adc_readings_t adc_values) {
    // uint8_t output[100];
    static uint8_t turn_ticks = 0;
    switch(events) {
        case NO_WALL_FOUND:
            *motor = (MotorController_t){IDLE, {0, 0}};
            Stop_Both_Wheels();
            break;
        case WALL_FOUND:
            Start_Both_Wheels();
            motor -> state = FORWARD;
            if(Set_Flag == LEFT_WALL) {
                // adjust = Update_PD(pd, adc_values.left);
                // sprintf((char*)output, "Control Output (WALL FOLLOW): %d\n\r", adjust);
                motor -> speed[0] = BASE_SPEED_TEST_2 + Update_PD(pd, adc_values.left);
                motor -> speed[1] = BASE_SPEED_TEST_2 - Update_PD(pd, adc_values.left);
                // UART0_OutString(output);
                Variable_Delay(2);
            }  
            if(Set_Flag == RIGHT_WALL) { 
                motor -> speed[0] = BASE_SPEED_TEST_2 - Update_PD(pd, adc_values.right);
                motor -> speed[1] = BASE_SPEED_TEST_2 + Update_PD(pd, adc_values.right);
            }
            break;
        case TURN:
            if(Set_Flag == LEFT_WALL)  *motor = (MotorController_t){RIGHT, {TEST_2_BASE_LOW, TEST_2_BASE_SHARP}};
            if(Set_Flag == RIGHT_WALL) *motor = (MotorController_t){LEFT, {TEST_2_BASE_SHARP, TEST_1_BASE_LOW}};
            Start_Both_Wheels();
            break;
        case U_TURN:
            if(Set_Flag == LEFT_WALL) { 
                // sprintf((char*)output, "Control Output (U-TURN): %d\n\r", adjust);
                // adjust = Update_PD(pd, adc_values.left);
                turn_ticks++;
                motor -> state = FORWARD;
                // pd -> error = pd -> setpoint - adc_values.left;
                motor -> speed[0] = BASE_SPEED_TEST_2 + 2.5*Update_PD(pd, adc_values.left);
                motor -> speed[1] = BASE_SPEED_TEST_2 - 0.5*Update_PD(pd, adc_values.left);
                if(turn_ticks >= TICKS_TEST_2) {
                    motor -> state = LEFT;
                    turn_ticks = 0;
                }
                // UART0_OutString(output);
                // Variable_Delay(2);
            }
            if(Set_Flag == RIGHT_WALL) { 
                motor -> state = RIGHT;
                motor -> speed[0] = BASE_SPEED_TEST_2 - Update_PD(pd, adc_values.right);
                motor -> speed[1] = BASE_SPEED_TEST_2 + Update_PD(pd, adc_values.right);
            }
            Start_Both_Wheels();
            break;
        default:
            *motor = (MotorController_t){IDLE, {0, 0}};
            Stop_Both_Wheels();
            break;
    }
}