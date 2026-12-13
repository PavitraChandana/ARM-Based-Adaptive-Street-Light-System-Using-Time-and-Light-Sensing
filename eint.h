
#ifndef EINT_H                    // Checks whether EINT_H is not already defined
#define EINT_H                    // Defines EINT_H to prevent multiple inclusion

#include <LPC21xx.H>              // Includes LPC2148 register definitions
#include "types.h"                // Includes user-defined data types like u8

extern volatile u8 menu_flag;     // Declares the menu flag defined in eint.c

void eint0_isr(void)__irq;        // Declares the EINT0 interrupt service routine
void InitEINT0(void);             // Declares the function used to initialize EINT0

#endif                             // Ends the header guard


