
#ifndef KPM_H                         // Checks whether KPM_H is not already defined
#define KPM_H                         // Defines KPM_H to prevent multiple inclusion

#include "types.h"                    // Includes user-defined data types like u8 and u32

void InitKPM(void);                   // Initializes the keypad pins
u8 ColScan(void);                     // Checks whether any keypad column is LOW
u8 RowCheck(void);                    // Identifies the row containing the pressed key
u8 ColCheck(void);                    // Identifies the column containing the pressed key
u8 KeyScan(void);                     // Scans the keypad and returns the pressed key
u32 ReadNum(void);                    // Reads a number from the keypad and returns it
void ReadNum2(u32 *num, u8 *lastKey);  // Reads a number and stores the number and last key using pointers

#endif                                // Ends the header guard




