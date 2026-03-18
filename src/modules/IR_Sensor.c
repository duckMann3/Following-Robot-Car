// IR_Sensor.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#include "IR_Sensor.h"
#include "../drivers/gpio.h"
#include "../drivers/adc.h"

output_string sensor_value_str;

void ADC_One_SharpIR_Output(uint32_t adc_value) {
  sprintf((char*)sensor_value_str, "ADC Value: %d\n\r", adc_value);
  UART0_OutString(sensor_value_str);
}

void ADC1_Three_SharpIR_Output(uint32_t left, uint32_t center, uint32_t right) {
  sprintf((char*)sensor_value_str, "ADC Values (left, center, right): %d, %d, %d\n\r", left, center, right);
  UART0_OutString(sensor_value_str);
}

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

// This function samples one value, apply a software filter to the value and
// returns filter result.  Some kind of filtering is required because 
// the IR distance sensors output occasional erroneous spikes.  
// This function implements a median filter:
// y(n) = median(x(n), x(n-1), x(n-2))
// Assumes: ADC has already been initialized. 

// This Function only takes in ONE ADC Value:
uint16_t ReadADCMedianFilter_Single_Channel(void){
  static uint16_t oldest=0, middle=0;	
  uint16_t newest;
	uint16_t NewValue;
	
  // newest = ADC0_InSeq3();  // From ADCOneSample Code read one value
  newest = ADC1_Single_Channel_InSeq2();     // read one value  
  NewValue = median(newest, middle, oldest);
  oldest = middle; 
  middle = newest; 
	return NewValue;
}

void ADC_OneSample_Test(void) {
  volatile uint16_t adc_value = ReadADCMedianFilter_Single_Channel();
  sprintf((char*)sensor_value_str, "ADC Value: %d\n\r", adc_value);
  UART0_OutString(sensor_value_str);
}

void ReadADCFIRFilter(unsigned long *ain2, unsigned long *ain9, unsigned long *ain8){
  //                   x(n-1)
  static unsigned long ain2previous=0; // after the first call, the value changed to 12
  static unsigned long ain9previous=0;
  static unsigned long ain8previous=0;
  // save some memory; these do not need to be 'static'
  //            x(n)
  unsigned long ain2newest;
  unsigned long ain9newest;
  unsigned long ain8newest;
  // ADC1_Three_Channel_InSeq2(&ain2newest, &ain9newest, &ain8newest); // sample AIN2(PE1), AIN9 (PE4), AIN8 (PE5)

  ADC_In298(&ain2newest, &ain9newest, &ain8newest); // sample AIN2(PE1), AIN9 (PE4), AIN8 (PE5)
  *ain2 = (ain2newest + ain2previous)/2;
  *ain9 = (ain9newest + ain9previous)/2;
  *ain8 = (ain8newest + ain8previous)/2;
  ain2previous = ain2newest; ain9previous = ain9newest; ain8previous = ain8newest;
}

void ReadADCIIRFilter(unsigned long *ain2, unsigned long *ain9, unsigned long *ain8){
  //                   y(n-1)
  static unsigned long filter2previous=0;
  static unsigned long filter9previous=0;
  static unsigned long filter8previous=0;
  // save some memory; these do not need to be 'static'
  //            x(n)
  unsigned long ain2newest;
  unsigned long ain9newest;
  unsigned long ain8newest;
  // ADC1_Three_Channel_InSeq2(&ain2newest, &ain9newest, &ain8newest); // sample AIN2(PE1), AIN9 (PE4), AIN8 (PE5)

  ADC_In298(&ain2newest, &ain9newest, &ain8newest); // sample AIN2(PE1), AIN9 (PE4), AIN8 (PE5)
  *ain2 = filter2previous = (ain2newest + filter2previous)/2;
  *ain9 = filter9previous = (ain9newest + filter9previous)/2;
  *ain8 = filter8previous = (ain8newest + filter8previous)/2;
}

// kind of filtering is required because the IR distance sensors
// output occasional erroneous spikes.  This is a median filter:
// y(n) = median(x(n), x(n-1), x(n-2))
// Assumes: ADC initialized by previously calling ADC_Init298()
void ReadADCMedianFilter(unsigned long *ain2, unsigned long *ain9, unsigned long *ain8){
  //                   x(n-2)        x(n-1)
  static unsigned long ain2oldest=0, ain2middle=0;
  static unsigned long ain9oldest=0, ain9middle=0;
  static unsigned long ain8oldest=0, ain8middle=0;
  // save some memory; these do not need to be 'static'
  //            x(n)
  unsigned long ain2newest;
  unsigned long ain9newest;
  unsigned long ain8newest;
  ADC_In298(&ain2newest, &ain9newest, &ain8newest); // sample AIN2(PE1), AIN9 (PE4), AIN8 (PE5)
  *ain2 = median(ain2newest, ain2middle, ain2oldest);
  *ain9 = median(ain9newest, ain9middle, ain9oldest);
  *ain8 = median(ain8newest, ain8middle, ain8oldest);
  ain2oldest = ain2middle; ain9oldest = ain9middle; ain8oldest = ain8middle;
  ain2middle = ain2newest; ain9middle = ain9newest; ain8middle = ain8newest;
}

// void ReadADCMedianFilter_Test(adc_readings_t* readings){
//   //                   x(n-2)        x(n-1)
//   static uint32_t ain1oldest=0, ain1middle=0;
//   static uint32_t ain2oldest=0, ain2middle=0;
//   static uint32_t ain3oldest=0, ain3middle=0;
//   // save some memory; these do not need to be 'static'
//   //            x(n)
//   uint32_t ain1newest;
//   uint32_t ain2newest;
//   uint32_t ain3newest;
//   ADC1_Three_Channel_InSeq2(&ain1newest, &ain2newest, &ain3newest); // sample AIN2(PE1), AIN9 (PE4), AIN8 (PE5)
//   readings -> center = median(ain1newest, ain1middle, ain1oldest);
//   readings -> right  = median(ain2newest, ain2middle, ain2oldest);
//   readings -> left   = median(ain3newest, ain3middle, ain3oldest);
//   ain1oldest = ain1middle; ain2oldest = ain2middle; ain3oldest = ain3middle;
//   ain1middle = ain1newest; ain2middle = ain2newest; ain3middle = ain3newest;
// }

void ReadADCMedianFilter_Test(adc_readings_t* readings){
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