
#include "delay.h"       // Includes delay function declarations
#include "types.h"       // Includes user-defined data types like u32

void delay_us(u32 dlyus) // Function to generate delay in microseconds
{
    for(dlyus *= 12; dlyus > 0; dlyus--); // Multiplies delay by 12 and decrements until it becomes zero
}

void delay_ms(u32 dlyms) // Function to generate delay in milliseconds
{
    for(dlyms *= 12000; dlyms > 0; dlyms--); // Multiplies delay by 12000 and decrements until it becomes zero
}

void delay_s(u32 dlys) // Function to generate delay in seconds
{
    for(dlys *= 12000000; dlys > 0; dlys--); // Multiplies delay by 12000000 and decrements until it becomes zero
}

