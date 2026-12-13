#ifndef OUTPUT_H                  // Checks whether OUTPUT_H is already defined
#define OUTPUT_H                  // Defines OUTPUT_H to prevent multiple inclusion

#include "types.h"                // Includes user-defined data types like u8

void Output_Init(void);            // Function declaration to initialize the LED output pin
void StreetLights_Set(u8 on);      // Function declaration to turn streetlights ON or OFF

#endif                             // Ends the header guard
