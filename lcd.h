
#ifndef LCD_H                         // Checks whether LCD_H is not defined.
#define LCD_H                         // Defines LCD_H to prevent multiple inclusion.

#include "types.h"                    // Includes user-defined data types.

/* LCD function declarations */

void WriteLCD(u8 byte);                // Sends one byte (command/data) to LCD.
void CmdLCD(u8 cmd);                   // Sends an instruction command to LCD.
void InitLCD(void);                    // Initializes LCD in 8-bit, 2-line mode.
void CharLCD(u8 asciiVal);             // Displays a single ASCII character on LCD.
void StrLCD(s8 *s);                    // Displays a null-terminated string on LCD.
void U32LCD(u32 n);                    // Displays an unsigned 32-bit integer on LCD.
void S32LCD(s32 n);                    // Displays a signed 32-bit integer on LCD.
void F32LCD(f32 fn, u8 nDP);           // Displays a floating-point number with specified decimal places.
void BuildCGRAM(const u8 *p, u8 nBytes); // Creates custom characters in LCD CGRAM.

#endif                                // Ends the LCD_H include guard.

