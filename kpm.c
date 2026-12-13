
//kpm.c
#include <LPC21xx.h>          // Includes LPC2148 register definitions
#include "delay.h"            // Includes delay function declarations
#include "types.h"            // Includes user-defined data types like u8 and u32
#include "defines.h"          // Includes common macros such as READBIT and WRITENIBBLE
#include "kpm_defines.h"      // Includes keypad row and column pin definitions
#include "kpm.h"              // Includes keypad function declarations
#include "lcd.h"              // Includes LCD function declarations
#include "lcd_defines.h"      // Includes LCD commands and pin definitions

/*
u8 kpmLUT[4][4]=             // Example keypad lookup table using numeric values
{
    {0,1,2,3},                // First keypad row
    {4,5,6,7},                // Second keypad row
    {8,9,10,11},              // Third keypad row
    {12,13,14,15}             // Fourth keypad row
};
*/

u8 kpmLUT[4][4]=              // Lookup table stores the character corresponding to each keypad position
{
    {'7','8','9','/'},        // First row keys
    {'4','5','6','X'},        // Second row keys
    {'1','2','3','-'},        // Third row keys
    {'C','0','=','+'}         // Fourth row keys
};

void InitKPM(void)
{
    //ground all row lines
    WRITENIBBLE(IODIR1,ROW0,15); // Configures all four row pins as output pins

    //all col lines are input high
    //default any input & high
}

u8 ColScan(void)
{
    u8 t;                                      // Stores the keypad column scan result

    t=(READNIBBLE(IOPIN1,COL0)<15)?0:1;       // If any column is LOW, returns 0; otherwise returns 1

    return t;                                  // Returns the column scan result
}

u8 RowCheck(void)
{
    u8 r;                                      // Stores the row number

    for(r=0;r<4;r++)                           // Checks the four keypad rows one by one
    {
        //ground iteratively one row
        //at a time,keeping other rows high
        WRITENIBBLE(IOPIN1,ROW0,~(1<<r));      // Makes the selected row LOW and the other rows HIGH

        //check if key was pressed in that row
        if(!ColScan())                         // Checks whether any column has become LOW
            break;                             // Stops when the pressed key's row is found
    }

    //re-initialize all rows as ground
    WRITENIBBLE(IOPIN1,ROW0,0);                // Makes all four row output pins LOW

    return r;                                  // Returns the detected row number
}

u8 ColCheck(void)
{
    u8 c;                                      // Stores the detected column number

    for(c=0;c<4;c++)                           // Checks the four keypad columns one by one
    {
        if(READBIT(IOPIN1,COL0+c)==0)          // Checks whether the current column pin is LOW
            break;                             // Stops when the pressed key's column is found
    }

    return c;                                  // Returns the detected column number
}

u8 KeyScan(void)
{
    u8 r,c,keyV;                               // r stores row, c stores column and keyV stores the key character

    //wait for any key press
    while(ColScan());                          // Waits until a key is pressed

    //if any key pressed,
    //identify row in which key was pressed
    r=RowCheck();                              // Finds the row containing the pressed key

    //identify col in which key was pressed
    c=ColCheck();                              // Finds the column containing the pressed key

    //extract key value from LUT
    keyV=kpmLUT[r][c];                         // Gets the key character using row and column numbers

    return keyV;                               // Returns the pressed key character
}

u32 ReadNum(void)
{
    u32 keyV,sum=0;                             // keyV stores the pressed key and sum stores the entered number

    while(1)                                   // Repeats until a non-numeric key is pressed
    {
        keyV=KeyScan();                        // Reads a keypad key

        if((keyV>='0') && (keyV<='9'))         // Checks whether the pressed key is a digit
        {
            sum=(sum*10)+(keyV-'0');           // Converts the digit character into a number and adds it to sum

            CmdLCD(GOTO_LINE2_POS0);           // Moves the LCD cursor to the second line
            U32LCD(sum);                       // Displays the entered number

            while(ColScan()==0);               // Waits until the pressed key is released
        }
        else
        {
            if(keyV=='C')                      // Checks whether the pressed key is C
            {
                CmdLCD(CLEAR_LCD);             // Clears the LCD
            }

            while(ColScan()==0);               // Waits until the pressed key is released
            break;                             // Stops reading the number
        }
    }

    return sum;                                // Returns the final entered number
}

void ReadNum2(u32 *num, u8 *lastKey)
{
    while(1)                                   // Repeats until '=' or 'C' is pressed
    {
        *lastKey = KeyScan();                  // Reads a keypad key and stores it through the pointer

        if((*lastKey >= '0') && (*lastKey <= '9')) // Checks whether the pressed key is a digit
        {
            *num = (*num * 10) + (*lastKey - '0'); // Converts the digit character into a number and adds it to the existing number

            CmdLCD(GOTO_LINE2_POS0);           // Moves the LCD cursor to the second line
            U32LCD(*num);                      // Displays the number entered so far
        }
        else if(*lastKey == '=' || *lastKey == 'C') // Checks whether '=' or 'C' was pressed
        {
            while(ColScan() == 0);             // Waits until the pressed key is released
            delay_ms(20);                      // Adds a small delay to avoid keypad bouncing
            break;                             // Stops reading the number
        }

        while(ColScan() == 0);                 // Waits until the pressed key is released
        delay_ms(20);                          // Adds a small delay before reading the next key
    }
}



