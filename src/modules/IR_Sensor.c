// IR_Sensor.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// This module implements the logic for the median filter function that will be used on our ADC values to reduce noise
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#include "IR_Sensor.h"
#include "../drivers/gpio.h"
#include "../drivers/adc.h"

output_string sensor_value_str;
// =========================================================
//       TEST FUNCTIONS FROM ADCOneSample & WALLFOLLOWER  
// =========================================================
// Median function: 
// A helper function for ReadADCMedianFilter()
uint16_t median(uint16_t u1, uint16_t u2, uint16_t u3){
  uint16_t result;
  if(u1>u2)
    if(u2>u3)   result=u2;     // u1>u2,u2>u3       u1>u2>u3
      else
        if(u1>u3) result=u3;   // u1>u2,u3>u2,u1>u3 u1>u3>u2
        else      result=u1;   // u1>u2,u3>u2,u3>u1 u3>u1>u2
  else
    if(u3>u2)   result=u2;     // u2>u1,u3>u2       u3>u2>u1
      else
        if(u1>u3) result=u1;   // u2>u1,u2>u3,u1>u3 u2>u1>u3
        else      result=u3;   // u2>u1,u2>u3,u3>u1 u2>u3>u1
  return(result);
}

void ReadADCMedianFilter(adc_readings_t* readings) {
  //                   x(n-2)        x(n-1)
  static uint32_t ain1oldest=0, ain1middle=0;
  static uint32_t ain2oldest=0, ain2middle=0;
  static uint32_t ain3oldest=0, ain3middle=0;
  // save some memory; these do not need to be 'static'
  //            x(n)
  uint32_t ain1newest;
  uint32_t ain2newest;
  uint32_t ain3newest;
  ADC1_Three_Channel_InSeq2(&ain1newest, &ain2newest, &ain3newest); // sample AIN2(PE1), AIN9 (PE4), AIN8 (PE5)
  readings -> center = median(ain1newest, ain1middle, ain1oldest);
  readings -> right  = median(ain2newest, ain2middle, ain2oldest);
  readings -> left   = median(ain3newest, ain3middle, ain3oldest);
  ain1oldest = ain1middle; ain2oldest = ain2middle; ain3oldest = ain3middle;
  ain1middle = ain1newest; ain2middle = ain2newest; ain3middle = ain3newest;
}