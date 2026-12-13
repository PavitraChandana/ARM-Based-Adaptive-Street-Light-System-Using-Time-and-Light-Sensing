
#ifndef DELAY_H             // Checks whether DELAY_H is already defined
#define DELAY_H             // Defines DELAY_H to prevent multiple inclusion

#include "types.h"          // Includes user-defined data types like u32

void delay_us(u32 dlyus);   // Function declaration for delay in microseconds
void delay_ms(u32 dlyms);   // Function declaration for delay in milliseconds
void delay_s(u32 dlys);     // Function declaration for delay in seconds

#endif                      // Ends the header guard

