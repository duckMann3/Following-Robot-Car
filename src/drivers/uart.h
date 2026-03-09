// uart.h
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#ifndef UART_H
#define UART_H
#include<stdint.h>

// Standard ASCII Symbols
#define CR    0x0D
#define LF    0x0A
#define BS    0x08
#define ESC   0x1B
#define SP    0x20
#define DEL   0x7F
#define NULL  0

#define MAX_STR_LEN 50

typedef uint8_t output_string[MAX_STR_LEN];

void UART0_Init(void);

void UART0_OutCRLF(void);

uint8_t UART0_InChar(void);

void UART0_OutChar(uint8_t data);

void UART0_OutString(uint8_t* ptr);

#endif