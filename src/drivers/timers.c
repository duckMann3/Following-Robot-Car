// timers.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes
#include "timers.h"

void Busy_Wait_Delay(void) {
    uint32_t volatile time = 0;
    time = 727240*100/91; // 0.5 sec
    while(time){
        time--;
    }
    for(time = 0; time < 1000; time+=10) {}
}

void Simple_Btn_Debounce(void) {
	// simple debouncing code: generate 20ms to 30ms delay
    for(uint32_t time=0; time < SIMPLE_DEBOUNCE_GEN_DELAY; time++) {}
}

void Variable_Delay(uint8_t delay) {
    uint32_t volatile time = 0;

    time = delay*200000; // 0.5 sec
    while(time) {
        time--;
    }
}

void PortB_Gptm_Init(void) {
    SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R1;
    while((SYSCTL_RCGCGPIO_R&SYSCTL_RCGCGPIO_R1) != SYSCTL_RCGCGPIO_R1) {}
    GPIO_PORTB_AMSEL_R &= ~GPIO_PORTB_TIMER_PIN_EN; // Disable analog function on PB6
    GPIO_PORTB_DIR_R   |=  GPIO_PORTB_TIMER_PIN_EN; // Set PB6 as output
    GPIO_PORTB_AFSEL_R |=  GPIO_PORTB_TIMER_PIN_EN; // Enable alternate function on PB6
    GPIO_PORTB_DEN_R   |=  GPIO_PORTB_TIMER_PIN_EN; // Enable digital I/O on PB6
}

void Timer3A_Init(void) {
    SYSCTL_RCGCTIMER_R |= SYSCTL_RCGCTIMER_R3; // Activate Timer3 clock
    while((SYSCTL_RCGCTIMER_R & SYSCTL_RCGCTIMER_R3) != SYSCTL_RCGCTIMER_R3) {} // Wait for Timer3 clock to be ready

    TIMER3_CTL_R   = 0;                         // Disable Timer3A during setup
    TIMER3_CTL_R  |= TIMER_CTL_TAOTE;           // Enable Timer3A to trigger ADC

    TIMER3_CFG_R   = TIMER_CFG_32_BIT_TIMER;    // Configure for 32-bit timer mode 
    TIMER3_TAMR_R  = TIMER_TAMR_TAMR_PERIOD;    // Configure for periodic mode
    TIMER3_TAMR_R |= TIMER3_TAMR_TAMR_CNT_DWN;  // Configure for count-down mode

    TIMER3_TAILR_R = RELOAD_TRIG - 1;           // Set reload value for 10ms delay (40 MHz Clock) 
    TIMER3_TAPR_R  = NO_PRESCALE;               // No prescaler

    TIMER3_IMR_R   = 0;                         // Disable Timer3A interrupt 
    TIMER3_ICR_R   = TIMER_ICR_TATOCINT; // Clear Timer3A timeout flag
    // TIMER3_IMR_R  |= TIMER_IMR_TATOIM;   // Enable Timer3A timeout interrupt

    // NVIC_PRI8_R = (NVIC_PRI8_R & TIMER3_INTERPT_MASK_BITS) | TIMER3_ENABLE_INTRPT_PRI_1; // Set Timer3A interrupt priority to 1
    // NVIC_EN1_R |= (1 << (35 - 32)); // Enable Timer3A interrupt in NVIC
}

void Timer3A_Start(void) {
    TIMER3_CTL_R |= TIMER_CTL_TAEN; // Enable Timer3A
}