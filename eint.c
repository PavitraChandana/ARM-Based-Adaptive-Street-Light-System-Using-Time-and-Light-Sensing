
#include <LPC21xx.h>                    // Includes LPC2148 register definitions
#include "types.h"                       // Includes user-defined data types like u8

#define EINT0_PIN_0_1 0                  // Defines the EINT0 pin number as P0.1
#define EINT0_PIN_FUNC 0x0000000C        // Defines the PINSEL0 function selection value for EINT0
#define EINT0_VIC_CHNO 14                // Defines the VIC interrupt channel number for EINT0

volatile u8 menu_flag=0;                 // Global flag used to indicate that the menu should open

void eint0_isr(void)__irq                 // EINT0 interrupt service routine
{
    menu_flag=1;                          // Sets the menu flag when an external interrupt occurs
    EXTINT=1<<0;                          // Clears the EINT0 interrupt flag
    VICVectAddr=0;                        // Signals the VIC that interrupt servicing is complete
}

void InitEINT0(void)
{
    PINSEL0&=~(3<<(1*2));                 // Clears the function selection bits for pin P0.1
    PINSEL0|=EINT0_PIN_FUNC;              // Selects the EINT0 function for pin P0.1

    VICVectCntl0=(1<<5)|EINT0_VIC_CHNO;   // Enables vectored interrupt slot 0 and selects channel 14
    VICVectAddr0=(unsigned int)eint0_isr; // Stores the address of the EINT0 ISR in VIC slot 0

    VICIntEnable=1<<EINT0_VIC_CHNO;       // Enables EINT0 interrupt in the VIC

    EXTMODE=1<<0;                         // Selects edge-triggered mode for EINT0
}





