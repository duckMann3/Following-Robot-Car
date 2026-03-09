// uart.c
// Course number: CECS 347
// Term: Spring 2026
// Project number: 2
// Module description: 
// A brief summary on modules tested in this module test file,
// including module list, responsibility and team member assignment
// Team #: Group 11
// Team members: David Ca, Jonathan Fuentes

#include <stdint.h>
#include "../tm4c123gh6pm.h"
#include "uart.h"

// ==========================================
//            UART0 Init MASKS & VALUES
// ==========================================
#define SYSCTL_RCGCUART_UART0   SYSCTL_RCGCUART_R0
#define SYSCTL_RCGCGPIO_PORTA   SYSCTL_RCGCGPIO_R0
#define GPIO_PORTA_EN           0x03

#define UART0_PCTL_VALUE        0x00000011
#define UART0_PCTL_MASK         0xFFFFFF00

void UART0_Init(void) {
  SYSCTL_RCGCUART_R |= SYSCTL_RCGCUART_UART0;
  SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_PORTA;

  /* 
   * Change this code to consider 40 MHz sytem clock and 115200 baud rate
   */
  UART0_CTL_R = 0;      // Disable UART
  UART0_IBRD_R = 21;    // IBRDG = int(System Clock / (HSE * Baud Rate))
  UART0_FBRD_R = 45;    // FBRD = int(Fractional * 64 + 0.5)

  UART0_LCRH_R = UART_LCRH_WLEN_8|UART_LCRH_FEN;   

  UART0_CTL_R |= UART_CTL_RXE|UART_CTL_TXE|UART_CTL_UARTEN; // Enable Tx, Rx and UART
  GPIO_PORTA_AFSEL_R |= GPIO_PORTA_EN;
  GPIO_PORTA_DEN_R   |= GPIO_PORTA_EN;

  GPIO_PORTA_PCTL_R = (GPIO_PORTA_PCTL_R&UART0_PCTL_MASK)+UART0_PCTL_VALUE;
  GPIO_PORTA_AMSEL_R  &= ~GPIO_PORTA_EN;
}

void UART0_OutCRLF(void) {
  // Function Purpose: Output a CR< LF to UART to get to a new line
  // Input: none
  // Output: none
  UART0_OutChar(CR);
  UART0_OutChar(LF);
}

// =============================================
//            UART0 InChar MASKS & VALUES
// =============================================
#define UART0_ISOLATE_8BIT_DATA 0xFF

uint8_t UART0_InChar(void) {
  // Function Purpose: Wait for new serial port input
  // Input: none
  // Output: ASCII code for key typed
  while((UART0_FR_R&UART_FR_RXFE) != 0);                  // Wait until the receiving FIFO is not empty
  return ((uint8_t)(UART0_DR_R&UART0_ISOLATE_8BIT_DATA)); // Return the received data (8-bit) from the data register
}

void UART0_OutChar(uint8_t data) {
  // Function Purpose: Output 8-bit to serial port
  // Input: letter is an 8-bit ASCII char to be transferreda
  // Output: none
  while((UART0_FR_R&UART_FR_TXFF) != 0);
  UART0_DR_R = data;
}

void UART0_OutString(uint8_t* ptr) {
  // Function Purpose: String (NULL termination)
  // Input: pointer to a NULL-terminated string to be transferred
  // Output: none
  while(*ptr) {
    UART0_OutChar(*ptr);
    ptr++;
  }
}
