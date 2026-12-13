
#include <LPC21xx.h>          // Includes LPC2148 register definitions
#include "types.h"            // Includes user-defined data types
#include "lcd_defines.h"      // Includes LCD commands and pin definitions
#include "lcd.h"              // Includes LCD function declarations
#include "kpm.h"              // Includes keypad function declarations
#include "delay.h"             // Includes delay function declarations
#include "ldr.h"               // Includes LDR and ADC function declarations
#include "rtc.h"               // Includes RTC function declarations
#include "output.h"            // Includes streetlight output function declarations
#include "eint.h"              // Includes external interrupt declarations
#include "menu.h"              // Includes menu function declarations

#define BRIGHT_LUX  100.0      // Defines the brightness threshold as 100 lux

s8 *dayName[7] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"}; // Stores weekday names from Sunday to Saturday

u8 InSchedule(u8 h, u8 m)
{
    u16 now = h * 60 + m;      // Converts current hour and minute into total minutes
    u16 on  = on_h * 60 + on_m; // Converts scheduled ON time into total minutes
    u16 off = off_h * 60 + off_m; // Converts scheduled OFF time into total minutes

    if (on < off)              // Checks whether the schedule is within the same day
        return (now >= on && now < off); // Returns 1 if current time is between ON and OFF time
    else                       // Executes when the schedule crosses midnight
        return (now >= on || now < off); // Returns 1 if current time is after ON or before OFF time
}

int main()
{
    u8 h, m, s, day, dark, lightsOn; // Stores time, weekday, darkness status and streetlight status
    u8 d, mo;                        // Stores date and month
    u16 y;                           // Stores year
    u8 firstStart;                   // Stores whether the RTC was stopped before initialization

    InitLCD();                       // Initializes the LCD
    InitKPM();                       // Initializes the keypad
    Output_Init();                   // Initializes streetlight output pins

    firstStart = ((CCR & 1) == 0);   // Checks whether the RTC enable bit is 0 before RTC initialization
    RTC_Init();                      // Initializes the RTC
    Read_LDR(&adc, &volt, &Rldr, &lux); // Reads the initial LDR and ADC values
    InitEINT0();                     // Initializes external interrupt EINT0 for opening the menu

    if (firstStart)                  // Checks whether this is the first RTC startup
    {
        RTC_SetTime(16, 0, 0);       // Sets the default time to 16:00:00
        RTC_SetDate(12, 11, 2026);   // Sets the default date to 12/11/2026
        RTC_SetDay(4);               // Sets the default weekday to Thursday (4)
    }

    StrLCD("Adaptive Street");      // Displays the project title on the first LCD line
    CmdLCD(GOTO_LINE2_POS0);         // Moves the cursor to the second LCD line
    StrLCD("Light Control");        // Displays the project subtitle
    delay_ms(1500);                  // Keeps the welcome message displayed for 1.5 seconds
    Show_Settings();                 // Displays the scheduled ON and OFF times
    delay_ms(2000);                  // Keeps the schedule displayed for 2 seconds
    CmdLCD(CLEAR_LCD);               // Clears the LCD before entering the main loop

    while (1)                        // Runs the streetlight control continuously
    {
        if (menu_flag)               // Checks whether the external interrupt requested the menu
        {
            Menu_Run();              // Opens the main menu
            Show_Settings();         // Displays the updated ON and OFF schedule after exiting the menu
            delay_ms(2000);          // Keeps the schedule displayed for 2 seconds
            CmdLCD(CLEAR_LCD);       // Clears the LCD before returning to normal display
        }

        RTC_GetTime(&h, &m, &s);     // Reads the current hour, minute and second
        day = RTC_GetDay() % 7;      // Gets the weekday and ensures the array index is between 0 and 6

        Read_LDR(&adc, &volt, &Rldr, &lux); // Reads the LDR sensor and calculates the light intensity

        if (lux > BRIGHT_LUX)        // Checks whether the measured brightness is above 100 lux
            dark = 0;                // Indicates that the surroundings are bright
        else                         // Executes when brightness is 100 lux or below
            dark = 1;                // Indicates that the surroundings are dark

        if (InSchedule(h, m) && dark) // Checks whether the current time is in the schedule and it is dark
            lightsOn = 1;            // Requests the streetlights to turn ON
        else                         // Executes if either condition is false
            lightsOn = 0;            // Requests the streetlights to turn OFF

        StreetLights_Set(lightsOn);  // Controls the streetlight outputs according to lightsOn

        CmdLCD(GOTO_LINE1_POS0);     // Moves the cursor to the first LCD line
        Print2(h); CharLCD(':');     // Displays the hour followed by a colon
        Print2(m); CharLCD(':');     // Displays the minute followed by a colon
        Print2(s);                   // Displays the second

        CmdLCD(GOTO_LINE1_POS0 + 13); // Moves the cursor to the weekday display position
        StrLCD(dayName[day]);        // Displays the weekday name

        RTC_GetDate(&d, &mo, &y);     // Reads the current date, month and year
        CmdLCD(GOTO_LINE2_POS0);     // Moves the cursor to the second LCD line
        Print2(d); CharLCD('/');     // Displays the date followed by a slash
        Print2(mo); CharLCD('/');    // Displays the month followed by a slash
        U32LCD(y);                   // Displays the year

        CmdLCD(GOTO_LINE2_POS0 + 13); // Moves the cursor to the streetlight status position

        if (lightsOn)                // Checks whether the streetlights are ON
            StrLCD(" ON");           // Displays ON on the LCD
        else                         // Executes when the streetlights are OFF
            StrLCD("OFF");           // Displays OFF on the LCD

        delay_ms(200);               // Waits for 200 milliseconds before the next update
    }
}
