
#include <LPC21xx.h>       // Includes LPC2148 controller register definitions
#include "types.h"         // Includes user-defined data types like u8
#include "delay.h"         // Includes delay function declarations
#include "output.h"        // Includes output function declarations

#define LED (1 << 24)      // Defines P1.24 as the LED pin

void Output_Init(void)     // Function to initialize the streetlight LED
{
    PINSEL2 &= ~(1 << 3);  // Configures P1.16-P1.25 as GPIO by clearing the trace function selection bit
    IODIR1 |= LED;         // Configures P1.24 as an output pin
    IOSET1 = LED;          // Sets P1.24 HIGH, so the active-LOW LED starts in OFF condition
}

void StreetLights_Set(u8 on) // Function to control the streetlight LED
{
    if (on)                  // Checks whether the on value is 1
        IOCLR1 = LED;        // Makes P1.24 LOW, turning the active-LOW LED ON
    else                     // Executes when the on value is 0
        IOSET1 = LED;        // Makes P1.24 HIGH, turning the active-LOW LED OFF
}
