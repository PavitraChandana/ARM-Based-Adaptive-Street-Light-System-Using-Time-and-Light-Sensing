
#include <LPC21xx.h>       // Includes LPC2148 register definitions.
#include "lcd_defines.h"   // Includes LCD pin numbers and command definitions.
#include "defines.h"       // Includes common bit manipulation macros.
#include "types.h"         // Includes user-defined data types.
#include "delay.h"         // Includes delay function declarations.

void WriteLCD(u8 byte)     // Function to write one byte to LCD.
{
    SETBIT(IOCLR0, LCD_RW);                  // Clears RW pin to select write operation.
    WRITEBYTE(IOPIN0, LCD_DATA, byte);       // Places 8-bit data on LCD data pins P0.8-P0.15.
    SETBIT(IOSET0, LCD_EN);                  // Makes LCD enable pin HIGH.
    delay_us(1);                             // Maintains enable HIGH for 1 microsecond.
    SETBIT(IOCLR0, LCD_EN);                  // Makes LCD enable pin LOW to latch data.
    delay_ms(2);                             // Waits for LCD to complete the operation.
}

void CmdLCD(u8 cmd)        // Function to send a command to LCD.
{
    SETBIT(IOCLR0, LCD_RS);                  // Makes RS LOW to select instruction register.
    WriteLCD(cmd);                           // Sends command byte to LCD.
}

void InitLCD(void)         // Function to initialize LCD.
{
    PINSEL0 &= ~((3U << 8) | (0xFFFFU << 16)); // Configures P0.4 and P0.8-P0.15 as GPIO.
    PINSEL1 &= ~0x3FU;                         // Configures P0.16 and P0.17 as GPIO.

    IODIR0 |= (0xFFU << LCD_DATA) |           // Configures LCD data pins as outputs.
              (1U << LCD_RS) |                // Configures RS pin as output.
              (1U << LCD_RW) |                // Configures RW pin as output.
              (1U << LCD_EN);                 // Configures EN pin as output.

    delay_ms(15);                             // Waits for LCD power-on initialization.

    CmdLCD(0x30);                             // Sends first 8-bit initialization command.
    delay_ms(4);                              // Waits for LCD initialization.

    delay_us(100);                            // Provides additional initialization delay.
    CmdLCD(0x30);                             // Sends second 8-bit initialization command.

    delay_us(100);                            // Waits before the next initialization command.
    CmdLCD(0x30);                             // Sends third 8-bit initialization command.

    CmdLCD(MODE_8BIT_2LINE);                  // Configures LCD in 8-bit, 2-line mode.
    CmdLCD(DSP_ON_CUR_OFF);                   // Enables display and disables cursor.
    CmdLCD(CLEAR_LCD);                        // Clears LCD display.
    CmdLCD(SHIFT_CUR_RIGHT);                  // Sets cursor movement direction to right.
}

void CharLCD(u8 asciiVal) // Function to display one character on LCD.
{
    SETBIT(IOSET0, LCD_RS);                   // Makes RS HIGH to select data register.
    WriteLCD(asciiVal);                       // Sends ASCII character to LCD.
}

void StrLCD(s8 *s)         // Function to display a null-terminated string.
{
    while (*s)                                 // Checks whether current character is not NULL.
    {
        CharLCD(*s++);                         // Displays character and increments pointer.
    }
}

void U32LCD(u32 n)         // Function to display unsigned 32-bit integer.
{
    s32 i = 0;                                 // Declares array index.
    u8 a[10];                                  // Stores maximum 10 decimal digits.

    if (n == 0U)                               // Checks whether the number is zero.
    {
        CharLCD('0');                          // Displays zero.
    }
    else
    {
        while (n > 0U)                         // Extracts digits until number becomes zero.
        {
            a[i++] = (n % 10U) + 48U;          // Extracts last digit and converts it to ASCII.
            n /= 10U;                          // Removes the last digit.
        }

        for (--i; i >= 0; i--)                 // Traverses stored digits in reverse order.
        {
            CharLCD(a[i]);                     // Displays each digit in correct order.
        }
    }
}


void S32LCD(s32 n)         // Function to display signed 32-bit integer.
{
    if (n < 0)                                 // Checks whether number is negative.
    {
        CharLCD('-');                          // Displays negative sign.
        n = -n;                                // Converts negative number into positive.
    }

    U32LCD(n);                                 // Displays the integer value.
}

void F32LCD(f32 fn, u8 nDP) // Function to display floating-point number.
{
    u32 n, i;                                  // Declares integer portion and loop counter.

    if (fn < 0.0)                              // Checks whether floating-point number is negative.
    {
        CharLCD('-');                          // Displays negative sign.
        fn = -fn;                              // Converts value into positive form.
    }

    n = fn;                                    // Extracts integer portion.
    U32LCD(n);                                 // Displays integer portion.
    CharLCD('.');                              // Displays decimal point.

    for (i = 0U; i < nDP; i++)                 // Repeats for required decimal places.
    {
        fn = (fn - n) * 10;                    // Extracts next decimal digit.
        n = fn;                                // Stores extracted digit.
        CharLCD(n + 48U);                      // Converts digit to ASCII and displays it.
    }
}

void BuildCGRAM(const u8 *p, u8 nBytes) // Function to create custom LCD characters.
{
    u32 i;                                    // Declares loop counter.

    CmdLCD(GOTO_CGRAM_START);                 // Selects CGRAM starting address.
    SETBIT(IOCLR0, LCD_RW);                   // Selects LCD write operation.
    SETBIT(IOSET0, LCD_RS);                   // Selects LCD data register.

    for (i = 0U; i < nBytes; i++)              // Repeats until all pattern bytes are written.
    {
        WriteLCD(p[i]);                       // Writes one custom character pattern byte.
    }

    CmdLCD(GOTO_LINE1_POS0);                  // Returns address counter to DDRAM position zero.
}

